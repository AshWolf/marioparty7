#include "REL/m784DLL.h"
#include "REL/m784DLL_vec.h"

static inline void *M784_VecData(M784_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M784_VecFree(M784_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1139C(data);
}

#define M784_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M784_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M784_SETSTATE(obj, lbl)      \
    {                                \
        M784_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* ---- the signs over the players (first file) ---- */

float lbl_1_bss_0;
float lbl_1_bss_4;
float lbl_1_bss_8;
float lbl_1_bss_C;
M784_WORLD *lbl_1_bss_10;

extern void *lbl_1_data_30[];
extern void *lbl_1_data_68[];
M784_PTMF lbl_1_data_0 = { 0, -1, fn_1_1290 };
M784_PTMF lbl_1_data_C = { 0, -1, fn_1_4D8 };
M784_PTMF lbl_1_data_18 = { 0, -1, fn_1_580 };
M784_PTMF lbl_1_data_24 = { 0, -1, fn_1_1290 };

/* Each side's camera bit, then the sign heights. */
const u32 lbl_1_rodata_10[14] = { 1, 2, 4, 8, 0, 0, 0, 0, 0x100, 0x200, 0x400, 0x800, 0x4000, 0x2000 };
const float lbl_1_rodata_48[8] = { 80.0f, 50.0f, 30.0f, 10.0f, 20.0f, 40.0f, 70.0f, 90.0f };
const u32 lbl_1_rodata_68[8] = { 0xA2000B, 0xA2000C, 0xA2000D, 0xA2000E, 0xA2000F, 0xA20010, 0xA20015, 0xA20016 };

ANIMDATA *fn_1_0(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

M784_SIGN *fn_1_44(M784_SIGN *sign, s32 playerNo, s32 side)
{
    s32 i;
    fn_1_1AE5C(&sign->listener, 9);
    fn_1_1D3F0(&sign->hook);
    sign->listener.vtbl = lbl_1_data_68;
    sign->hook.vtbl = lbl_1_data_68 + 4;
    fn_1_165A0(&sign->recv);
    sign->listener.vtbl = lbl_1_data_30;
    sign->hook.vtbl = lbl_1_data_30 + 4;
    sign->recv.vtbl = lbl_1_data_30 + 8;
    sign->playerNo = playerNo;
    sign->side = side;
    sign->scale = 0.0f;
    sign->unk68 = 0;
    fn_1_166A8(&sign->recv, 0);
    sign->unk60 = 3;
    sign->animNo = 0;
    for (i = 0; i < 6; i++) {
        u32 dataNum = lbl_1_rodata_68[i];
        sign->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    }
    {
        u32 dataNum = lbl_1_rodata_68[6];
        sign->frame = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    }
    {
        u32 dataNum = lbl_1_rodata_68[7];
        sign->shadow = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    }
    sign->pos.x = 0.0f;
    sign->pos.y = 0.0f;
    sign->pos.z = 0.0f;
    fn_1_1F3A4(&sign->hook.model, lbl_1_rodata_10[sign->side]);
    fn_1_1F36C(&sign->hook.model, 6);
    M784_SETSTATE(sign, lbl_1_data_0);
    if (sign->playerNo <= 3) {
        sign->ofs.x = 50.0f;
        sign->ofs.y = 100.0f;
        sign->ofs.z = 0.0f;
    }
    else {
        sign->ofs.x = -50.0f;
        sign->ofs.y = 100.0f;
        sign->ofs.z = 0.0f;
    }
    return sign;
}

M784_SIGN *fn_1_2E8(M784_SIGN *sign, s16 del)
{
    if (sign) {
        sign->listener.vtbl = lbl_1_data_30;
        sign->hook.vtbl = lbl_1_data_30 + 4;
        sign->recv.vtbl = lbl_1_data_30 + 8;
        fn_1_165BC(&sign->recv, 0);
        if (sign) {
            sign->listener.vtbl = lbl_1_data_68;
            sign->hook.vtbl = lbl_1_data_68 + 4;
            fn_1_1D444(&sign->hook, 0);
        }
        fn_1_1AF38(&sign->listener, 0);
        if (del > 0) {
            fn_1_1139C(sign);
        }
    }
    return sign;
}

void fn_1_3A8(M784_SIGN *sign)
{
    if (fn_1_11154(&sign->state)) {
        M784_CALLPTMF1(sign->state, sign);
    }
}

void fn_1_3F0(M784_SIGN *sign, M784_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            M784_SETSTATE(sign, lbl_1_data_C);
            break;
        case 4:
            M784_SETSTATE(sign, lbl_1_data_18);
            break;
        case 6:
            M784_SETSTATE(sign, lbl_1_data_24);
            break;
    }
}

/* Follows the player and grows while they stand on a spot. */
void fn_1_4D8(M784_SIGN *sign)
{
    M784_WORLD *world = lbl_1_bss_10;
    M784_WPLAYER *wp = &world->players[sign->playerNo];
    sign->pos.x = wp->pos.x;
    sign->pos.y = wp->pos.y;
    sign->pos.z = wp->pos.z;
    PSVECAdd(&sign->pos, &sign->ofs, &sign->pos);
    if (wp->inside = fn_1_670(sign)) {
        fn_1_5A8(sign);
    }
    else {
        fn_1_60C(sign);
    }
}

void fn_1_580(M784_SIGN *sign)
{
    fn_1_60C(sign);
}

void fn_1_5A8(M784_SIGN *sign)
{
    if (sign->scale >= 0.8f) {
        sign->scale = 1.0f;
    }
    else if (sign->scale < 1.0f) {
        sign->scale += 0.1f;
    }
}

void fn_1_60C(M784_SIGN *sign)
{
    if (sign->scale <= 0.2f) {
        sign->scale = 0.0f;
    }
    else if (sign->scale > 0.0f) {
        sign->scale -= 0.2f;
    }
}

/* TRUE when the player stands within reach of an open spot on their side. */
u8 fn_1_670(M784_SIGN *sign)
{
    M784_WORLD *world = lbl_1_bss_10;
    M784_WPLAYER *wp = &world->players[sign->playerNo];
    s32 i;
    for (i = 0; i < 6; i++) {
        M784_SPOT *spot = &world->spots[sign->side][i];
        float dist = sqrtf(PSVECSquareDistance(&wp->pos, &spot->pos));
        if (lbl_1_bss_4 >= dist) {
            sign->animNo = spot->animNo;
            wp->animNo = spot->value;
            if (spot->open == 0) {
                sign->scale = 0.0f;
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

const HuVecF lbl_1_rodata_C0[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
const HuVecF lbl_1_rodata_F0[4] = { { 0.0f, -5.0f, 0.0f }, { 0.0f, -5.0f, 0.0f }, { 0.0f, -5.0f, 0.0f }, { 0.0f, -5.0f, 0.0f } };
const GXColor lbl_1_rodata_120 = { 0xFF, 0xFF, 0xFF, 0xFF };

/* Draws the sign: the picture and its frame, then the shadow under it. */
void fn_1_8AC(M784_SIGN *sign, Mtx *view)
{
    HuVecF pic[4];
    HuVecF shadow[4];
    Mtx trans;
    Mtx mtx;
    GXColor color;
    memcpy(pic, lbl_1_rodata_C0, sizeof(pic));
    pic[0].x = -lbl_1_bss_C * sign->scale;
    pic[0].z = lbl_1_bss_C * sign->scale;
    pic[1].x = lbl_1_bss_C * sign->scale;
    pic[1].z = lbl_1_bss_C * sign->scale;
    pic[2].x = lbl_1_bss_C * sign->scale;
    pic[2].z = -lbl_1_bss_C * sign->scale;
    pic[3].x = -lbl_1_bss_C * sign->scale;
    pic[3].z = -lbl_1_bss_C * sign->scale;
    memcpy(shadow, lbl_1_rodata_F0, sizeof(shadow));
    shadow[0].x = -lbl_1_bss_8 * sign->scale;
    shadow[0].z = lbl_1_bss_8 * sign->scale + 15.000001f;
    shadow[1].x = lbl_1_bss_8 * sign->scale;
    shadow[1].z = lbl_1_bss_8 * sign->scale + 15.000001f;
    shadow[2].x = lbl_1_bss_8 * sign->scale;
    shadow[2].z = -lbl_1_bss_8 * sign->scale + 15.000001f;
    shadow[3].x = -lbl_1_bss_8 * sign->scale;
    shadow[3].z = -lbl_1_bss_8 * sign->scale + 15.000001f;
    PSMTXTrans(trans, sign->pos.x, sign->pos.y + 200.0f, sign->pos.z);
    PSMTXRotRad(mtx, 'x', 3.6651914f);
    PSMTXConcat(trans, mtx, mtx);
    PSMTXConcat(*view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    HuSprTexLoad(sign->anims[sign->animNo], 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(sign->frame, 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(sign->shadow, 0, GX_TEXMAP2, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    {
        GXColor c = lbl_1_rodata_120;
        color = c;
    }
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    if (sign->playerNo <= 3) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    }
    else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP2, GX_COLOR0A0);
    }
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(pic[0].x, pic[0].y, pic[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(pic[1].x, pic[1].y, pic[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(pic[2].x, pic[2].y, pic[2].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(pic[3].x, pic[3].y, pic[3].z);
    GXTexCoord2f32(0.0f, 1.0f);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(shadow[0].x, shadow[0].y, shadow[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(shadow[1].x, shadow[1].y, shadow[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(shadow[2].x, shadow[2].y, shadow[2].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(shadow[3].x, shadow[3].y, shadow[3].z);
    GXTexCoord2f32(0.0f, 1.0f);
}

M784_SIGN *fn_1_1210(M784_SIGN *sign, s16 del)
{
    if (sign) {
        sign->listener.vtbl = lbl_1_data_68;
        sign->hook.vtbl = lbl_1_data_68 + 4;
        fn_1_1D444(&sign->hook, 0);
        fn_1_1AF38(&sign->listener, 0);
        if (del > 0) {
            fn_1_1139C(sign);
        }
    }
    return sign;
}

void fn_1_1290(M784_SIGN *sign) { }

void fn_1_1294(void)
{
    lbl_1_bss_0 = 0.27240694f;
    lbl_1_bss_4 = 100.0f;
    lbl_1_bss_8 = 48.0f;
    lbl_1_bss_C = 80.0f;
}
