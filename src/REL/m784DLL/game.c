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

void fn_1_1300(void);
void fn_1_1308(void);
void fn_1_1310(void);
void fn_1_1318(void);

#ifdef __MWERKS__
asm void fn_1_12F8(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_1210
}

asm void fn_1_1300(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_8AC
}

asm void fn_1_1308(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2E8
}

asm void fn_1_1310(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_3F0
}

asm void fn_1_1318(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_2E8
}
#else
void fn_1_12F8(void) { }
void fn_1_1300(void) { }
void fn_1_1308(void) { }
void fn_1_1310(void) { }
void fn_1_1318(void) { }
#endif

void *lbl_1_data_30[14] = { NULL, NULL, fn_1_2E8, fn_1_3A8, NULL, NULL, fn_1_1308, fn_1_1300, NULL, NULL, fn_1_1318, fn_1_1310,
    fn_1_8AC, fn_1_3F0 };
void *lbl_1_data_68[8] = { NULL, NULL, fn_1_1210, NULL, NULL, NULL, fn_1_12F8, NULL };

/* ---- the camera director (second file) ---- */

float lbl_1_bss_20;
float lbl_1_bss_24;
M784_STAGEW *lbl_1_bss_28;
M784_CAMDIR *lbl_1_bss_2C;

extern void *lbl_1_data_EC[];
M784_PTMF lbl_1_data_88 = { 0, -1, fn_1_1820 };
M784_PTMF lbl_1_data_94 = { 0, -1, fn_1_1820 };
M784_PTMF lbl_1_data_A0 = { 0, -1, fn_1_1970 };
M784_PTMF lbl_1_data_AC = { 0, -1, fn_1_1820 };
M784_PTMF lbl_1_data_B8 = { 0, -1, fn_1_1868 };
M784_PTMF lbl_1_data_C4 = { 0, -1, fn_1_1824 };
/* A debug line, in Shift JIS: the motion has finished. */
char lbl_1_data_D0[] = "\x83\x82\x81\x5B\x83\x56\x83\x87\x83\x93\x82\xAA\x8F\x49\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\n";

const u32 lbl_1_rodata_140[4] = { 1, 2, 4, 8 };
const M784_CAMQUAT lbl_1_rodata_1C8[6] = {
    { { 18.4034729f, 584.553589f, 1205.9762f }, { -0.432801306f, 0.00102969189f, 0.000494351261f, 0.901488721f } },
    { { -3.95633101f, 1772.7356f, 1566.03015f }, { -0.440014094f, 0.00102525391f, 0.000502373266f, 0.897990167f } },
    { { -3.95633101f, 1772.7356f, 1566.03015f }, { -0.440014094f, 0.00102525391f, 0.000502373266f, 0.897990167f } },
    { { 140.666687f, 178.638718f, 2362.07471f }, { -0.10987585f, -0.0554940365f, -0.00614429824f, 0.99237597f } },
    { { 140.666687f, 178.638718f, 2362.07471f }, { -0.10987585f, -0.0554940365f, -0.00614429824f, 0.99237597f } },
    { { 13.27001f, 793.181885f, 736.445129f }, { -0.228643253f, 0.00939308293f, 0.00220621214f, 0.973462522f } },
};
const s32 lbl_1_rodata_270[16] = { 0, 0, 640, 640, -80, 640, 640, 0, 80, 640, 640, 0, 240, 640, 640, 0 };
const s32 lbl_1_rodata_2B0[16] = { -240, 1, 640, 158, -80, 161, 640, 158, 80, 321, 640, 158, 240, 481, 640, 158 };
const s32 lbl_1_rodata_2F0[8] = { 0, 168, 320, 472, 0, 0, 0, 0 };
const s32 lbl_1_rodata_310[8] = { 168, 152, 152, 168, 0, 0, 0, 0 };

ANIMDATA *fn_1_1320(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

M784_CAMDIR *fn_1_136C(M784_CAMDIR *dir)
{
    M784_STAGEW *stage;
    s32 views[16];
    s32 views2[16];
    s32 xs[8];
    s32 ws[8];
    s32 i;
    u8 *base;

    fn_1_1AE5C(&dir->listener, 7);
    fn_1_165A0(&dir->recv);
    base = (u8 *)&dir->recv + 4;
    if (base) {
        base -= 0x14;
    }
    lbl_1_bss_2C = (M784_CAMDIR *)base;
    dir->listener.vtbl = lbl_1_data_EC;
    dir->recv.vtbl = lbl_1_data_EC + 4;
    fn_1_15720(&dir->dbg);
    dir->timer = 0;
    dir->sliding = 0;
    fn_1_166A8(&dir->recv, 0);
    stage = lbl_1_bss_28;
    fn_1_166A8(&dir->recv, 0);
    Hu3DCameraCreate(15);
    Hu3DBGColorSet(0, 0, 0);
    memcpy(views, lbl_1_rodata_270, sizeof(views));
    memcpy(views2, lbl_1_rodata_2B0, sizeof(views2));
    memcpy(xs, lbl_1_rodata_2F0, sizeof(xs));
    memcpy(ws, lbl_1_rodata_310, sizeof(ws));
    dir->split[0] = 640;
    dir->split[1] = 640;
    dir->split[2] = 640;
    fn_1_F580(TRUE);
    fn_1_F714(2);
    fn_1_F7F4(dir->split, 3);
    fn_1_F600(0.8333333f);
    for (i = 0; i < 4; i++) {
        M784_MODEL *model;
        fn_1_F5BC(lbl_1_rodata_140[i]);
        model = stage->models[i];
        Hu3DCameraMotionOn(model->id, lbl_1_rodata_140[i]);
        Hu3DModelAttrSet(model->id, 0x40000002);
        Hu3DCameraPerspectiveSet(lbl_1_rodata_140[i], 45.0f, 1.0f, 6000.0f, 1.2f);
    }
    M784_SETSTATE(dir, lbl_1_data_88);
    fn_1_13DA4((M784_CAMERA *)&dir->dbg, (M784_CAMQUAT *)lbl_1_rodata_1C8);
    return dir;
}

M784_CAMDIR *fn_1_173C(M784_CAMDIR *dir, s16 del)
{
    if (dir) {
        dir->listener.vtbl = lbl_1_data_EC;
        dir->recv.vtbl = lbl_1_data_EC + 4;
        if ((u8 *)&dir->recv + 4) {
            lbl_1_bss_2C = NULL;
        }
        fn_1_165BC(&dir->recv, 0);
        fn_1_1AF38(&dir->listener, 0);
        if (del > 0) {
            fn_1_1139C(dir);
        }
    }
    return dir;
}

void fn_1_17D8(M784_CAMDIR *dir)
{
    if (fn_1_11154(&dir->state)) {
        M784_CALLPTMF1(dir->state, dir);
    }
}

void fn_1_1820(M784_CAMDIR *dir) { }

void fn_1_1824(M784_CAMDIR *dir)
{
    M784_SETSTATE(dir, lbl_1_data_94);
}

/* After the wait, plays the four stage camera motions at double speed. */
void fn_1_1868(M784_CAMDIR *dir)
{
    M784_STAGEW *stage = lbl_1_bss_28;
    u8 done = 0;
    s32 i;
    if (dir->timer > 0 && --dir->timer == 0) {
        done = 1;
    }
    if (done) {
        for (i = 0; i < 4; i++) {
            M784_MODEL *model = stage->models[i];
            Hu3DMotionSpeedSet(model->id, 2.0f);
            Hu3DModelAttrReset(model->id, 0x40000002);
        }
        M784_SETSTATE(dir, lbl_1_data_A0);
    }
}

void fn_1_1970(M784_CAMDIR *dir)
{
    if (dir->sliding) {
        fn_1_1AF8(dir);
    }
    if (fn_1_1B70(dir)) {
        M784_SETSTATE(dir, lbl_1_data_AC);
    }
}

void fn_1_19F8(M784_CAMDIR *dir) { }

void fn_1_19FC(M784_CAMDIR *dir, M784_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            dir->timer = fn_1_1F40(2.0f);
            dir->sliding = 1;
            M784_SETSTATE(dir, lbl_1_data_B8);
            break;
        case 3:
            M784_SETSTATE(dir, lbl_1_data_C4);
            break;
        case 5:
            break;
    }
}

/* Stops sliding once the first stage camera motion has ended. */
void fn_1_1AF8(M784_CAMDIR *dir)
{
    M784_STAGEW *stage = lbl_1_bss_28;
    M784_MODEL *model = stage->models[0];
    if (fn_1_202DC(model)) {
        printf(lbl_1_data_D0);
        dir->sliding = 0;
    }
}

const s32 lbl_1_rodata_348[3] = { 167, 319, 472 };
const float lbl_1_rodata_354[5] = { 0.0f, 0.0f, 0.0f, 0.0f, 640.0f };
const float lbl_1_rodata_368[4] = { 16.0f, 0.0f, 0.0f, 16.0f };

/* Slides the view borders toward their final places and fixes each view's aspect. TRUE when all
 * have arrived. */
u8 fn_1_1B70(M784_CAMDIR *dir)
{
    s32 goal[3];
    float edge[5];
    float pad[4];
    s32 arrived;
    s32 i;
    s32 j;
    memcpy(goal, lbl_1_rodata_348, sizeof(goal));
    memcpy(edge, lbl_1_rodata_354, sizeof(edge));
    edge[1] = dir->split[0];
    edge[2] = dir->split[1];
    edge[3] = dir->split[2];
    memcpy(pad, lbl_1_rodata_368, sizeof(pad));
    arrived = 0;
    for (i = 0; i < 4; i++) {
        if (dir->split[i] >= goal[i] + (3 - i) * 3) {
            dir->split[i] -= (3 - i) * 3;
        }
        else {
            dir->split[i] = goal[i];
            arrived++;
        }
    }
    fn_1_F7F4(dir->split, 3);
    for (j = 0; j < 4; j++) {
        float w = 640.0f * ((edge[j + 1] - edge[j]) / 152.0f);
        float h = 4.0f * (480.0f * ((edge[j + 1] - edge[j]) / 152.0f));
        switch (j) {
            case 1:
            case 2:
                Hu3DCamera[j].aspect = w / h / 1.2f;
                break;
            case 3:
                Hu3DCamera[j].aspect = w / h;
                break;
        }
    }
    if (arrived < 7) {
        return 0;
    }
    Hu3DCamera[0].aspect = (640.0f * ((edge[1] - edge[0]) / 152.0f)) / (4.0f * (480.0f * ((edge[1] - edge[0]) / 152.0f)));
    return 1;
}

void *fn_1_1EE4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

float fn_1_1F40(float sec)
{
    return 60.0f * sec;
}

void fn_1_1F54(void)
{
    lbl_1_bss_20 = 0.27240694f;
    lbl_1_bss_24 = 100.0f;
}

void fn_1_1F90(void);

#ifdef __MWERKS__
asm void fn_1_1F88(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_19FC
}

asm void fn_1_1F90(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_173C
}
#else
void fn_1_1F88(void) { }
void fn_1_1F90(void) { }
#endif

void *lbl_1_data_EC[9] = { NULL, NULL, fn_1_173C, fn_1_17D8, NULL, NULL, fn_1_1F90, fn_1_1F88, fn_1_19FC };

/* ---- debug outlines over the spots (third file) ---- */

float lbl_1_bss_30;
float lbl_1_bss_34;

extern void *lbl_1_data_110[];
const GXColor lbl_1_rodata_3FC = { 0x00, 0xFF, 0x00, 0xFF };

M784_SPOTDBG *fn_1_1F98(M784_SPOTDBG *dbg)
{
    M784_WORLD *world;
    s32 i;
    s32 j;
    fn_1_1AE5C(&dbg->listener, 9);
    fn_1_1D3F0(&dbg->hook);
    dbg->listener.vtbl = lbl_1_data_68;
    dbg->hook.vtbl = lbl_1_data_68 + 4;
    dbg->listener.vtbl = lbl_1_data_110;
    dbg->hook.vtbl = lbl_1_data_110 + 4;
    dbg->size = 16.0f;
    fn_1_1F36C(&dbg->hook.model, 4);
    world = lbl_1_bss_10;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            M784_SPOT *spot = &world->spots[i][j];
            dbg->pos[i][j].x = spot->pos.x;
            dbg->pos[i][j].y = spot->pos.y;
            dbg->pos[i][j].z = spot->pos.z;
        }
    }
    return dbg;
}

M784_SPOTDBG *fn_1_20D8(M784_SPOTDBG *dbg, s16 del)
{
    if (dbg) {
        dbg->listener.vtbl = lbl_1_data_110;
        dbg->hook.vtbl = lbl_1_data_110 + 4;
        if (dbg) {
            dbg->listener.vtbl = lbl_1_data_68;
            dbg->hook.vtbl = lbl_1_data_68 + 4;
            fn_1_1D444(&dbg->hook, 0);
        }
        fn_1_1AF38(&dbg->listener, 0);
        if (del > 0) {
            fn_1_1139C(dbg);
        }
    }
    return dbg;
}

void fn_1_217C(M784_SPOTDBG *dbg) { }

/* Draws a green square over every spot. */
void fn_1_2180(M784_SPOTDBG *dbg, Mtx *view)
{
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            Mtx trans;
            Mtx mtx;
            GXColor color;
            PSMTXTrans(trans, dbg->pos[i][j].x, dbg->pos[i][j].y + 150.0f, dbg->pos[i][j].z);
            PSMTXRotRad(mtx, 'x', 0.0f);
            PSMTXConcat(trans, mtx, mtx);
            PSMTXConcat(*view, mtx, mtx);
            GXLoadPosMtxImm(mtx, GX_PNMTX0);
            GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
            GXSetCullMode(GX_CULL_NONE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
            GXSetZCompLoc(GX_TRUE);
            GXSetAlphaUpdate(GX_TRUE);
            GXSetColorUpdate(GX_TRUE);
            GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
            {
                GXColor c = lbl_1_rodata_3FC;
                color = c;
            }
            GXSetTevColor(GX_TEVREG0, color);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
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
            GXPosition3f32(-dbg->size, 0.0f, dbg->size);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(dbg->size, 0.0f, dbg->size);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(dbg->size, 0.0f, -dbg->size);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(-dbg->size, 0.0f, -dbg->size);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
}

void fn_1_2654(void)
{
    lbl_1_bss_30 = 0.27240694f;
    lbl_1_bss_34 = 100.0f;
}
