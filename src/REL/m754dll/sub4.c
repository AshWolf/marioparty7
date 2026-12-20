#include "REL/nomath.h"
#include "REL/m754dll.h"

/* Stores a vector into a float[3]-style field (the game indexes the copy's members). */
#define M754_VecStore(dst, src) \
    { \
        ((float *)&(dst))[0] = (src).x; \
        ((float *)&(dst))[1] = (src).y; \
        ((float *)&(dst))[2] = (src).z; \
    }

/* The stage: the turning tiles, the rails and posts between them, and their models. */

/* Tile type of each floor tile (row * 4 + column). */
const s32 lbl_1_rodata_1208[20] = { 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1 };
/* Starting turn of each tile, one row of 20 per route. */
const float lbl_1_rodata_1258[6][20] = {
    { 90.0f, 0.0f, 0.0f, 270.0f, 90.0f, 0.0f, 90.0f, 270.0f, 180.0f, 90.0f, 90.0f, 90.0f, 90.0f, 180.0f, 180.0f, 270.0f, 90.0f, 180.0f, 90.0f, 270.0f },
    { 90.0f, 0.0f, 0.0f, 270.0f, 180.0f, 270.0f, 0.0f, 270.0f, 90.0f, 90.0f, 0.0f, 270.0f, 0.0f, 270.0f, 180.0f, 0.0f, 90.0f, 0.0f, 180.0f, 270.0f },
    { 90.0f, 0.0f, 0.0f, 270.0f, 90.0f, 270.0f, 0.0f, 270.0f, 90.0f, 180.0f, 0.0f, 270.0f, 90.0f, 90.0f, 270.0f, 270.0f, 90.0f, 270.0f, 180.0f, 180.0f },
    { 90.0f, 270.0f, 0.0f, 270.0f, 90.0f, 0.0f, 0.0f, 270.0f, 270.0f, 270.0f, 270.0f, 0.0f, 90.0f, 270.0f, 180.0f, 270.0f, 90.0f, 180.0f, 180.0f, 270.0f },
    { 90.0f, 0.0f, 180.0f, 270.0f, 180.0f, 0.0f, 90.0f, 180.0f, 90.0f, 180.0f, 270.0f, 270.0f, 90.0f, 180.0f, 90.0f, 0.0f, 90.0f, 180.0f, 180.0f, 270.0f },
    { 0.0f, 0.0f, 90.0f, 270.0f, 90.0f, 90.0f, 270.0f, 270.0f, 90.0f, 180.0f, 0.0f, 270.0f, 90.0f, 180.0f, 90.0f, 270.0f, 90.0f, 180.0f, 180.0f, 270.0f },
};
/* Collision group of each tile. */
const u32 lbl_1_rodata_1438[20] = {
    1 << 0, 1 << 1, 1 << 2, 1 << 3, 1 << 4, 1 << 5, 1 << 6, 1 << 7, 1 << 8, 1 << 9,
    1 << 10, 1 << 11, 1 << 12, 1 << 13, 1 << 14, 1 << 15, 1 << 16, 1 << 17, 1 << 18, 1 << 19,
};

M754_PTMF lbl_1_data_1E0 = { 0, -1, fn_1_C630 };
M754_PTMF lbl_1_data_1EC = { 0, -1, fn_1_C6A4 };
void *lbl_1_data_1F8[3] = { NULL, NULL, fn_1_C5E8 };

void *fn_1_AB40(void *this, s16 del)
{
    if (this && del > 0) {
        fn_1_37F8(this);
    }
    return this;
}

M754_STAGE *fn_1_AB8C(M754_STAGE *this, s16 *tmplMdl)
{
    s32 i;

    fn_1_2B8(&this->base, 0x66, 0, 0);
    this->base.vtbl = (M754_VTBL *)lbl_1_data_1F8;
    {
        M754_STAGEWORK *w = &this->w;

        __construct_array(w->tile, fn_1_AD18, fn_1_ACC0, sizeof(M754_TILE), 20);
    }
    memset(&this->w, 0, sizeof(M754_STAGEWORK));
    for (i = 0; i < 7; i++) {
        this->w.tmplMdl[i] = (s16)(s32)tmplMdl[i];
    }
    fn_1_AE60(this);
    return this;
}

M754_STAGEWORK *fn_1_AC5C(M754_STAGEWORK *this, s16 del)
{
    if (this) {
        __destroy_arr(this->tile, fn_1_ACC0, sizeof(M754_TILE), 20);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

static inline void M754_ColDtor(M754_COLOBJ *col, s16 del)
{
    if (col) {
        if (del > 0) {
            fn_1_37F8(col);
        }
    }
}

M754_TILE *fn_1_ACC0(M754_TILE *this, s16 del)
{
    if (this) {
        M754_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

M754_TILE *fn_1_AD18(M754_TILE *this)
{
    memset(&this->col, 0, 4);
    return this;
}

static inline void M754_StageWorkDtor(M754_STAGEWORK *this, s16 del)
{
    if (this) {
        __destroy_arr(this->tile, fn_1_ACC0, sizeof(M754_TILE), 20);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
}

M754_STAGE *fn_1_AD54(M754_STAGE *this, s16 del)
{
    s32 i;
    s32 j;
    s32 k;

    if (this) {
        this->base.vtbl = (M754_VTBL *)lbl_1_data_1F8;
        for (i = 0; i < 20; i++) {
            Hu3DModelKill(this->w.tile[i].mdlId[0]);
        }
        for (j = 0; j < 33; j++) {
            Hu3DModelKill(this->w.rail[j].mdlId[0]);
        }
        for (k = 0; k < 16; k++) {
            Hu3DModelKill(this->w.post[k].mdlId);
        }
        M754_StageWorkDtor(&this->w, 0);
        fn_1_370(&this->base, 0);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

static inline s16 M754_GameColMdlGet(M754_GAME *game, s32 no)
{
    s16 mdlId = game->colMdl[no];

    return mdlId;
}

static inline s16 M754_GameColMdlGet2(M754_GAME *game, s32 no)
{
    return game->colMdl[no];
}

/* Builds the course: a random route, the tiles, rails, cells and the four end posts. */
void fn_1_AE60(M754_STAGE *this)
{
    s32 unused3;
    s32 unused2;
    s32 unused1;
    s32 railNo;
    s32 postNo;
    s32 unused5;
    s32 unused4;
    s32 row;
    s32 col;
    s32 z;
    s32 x;
    s32 m;
    s32 no;
    s32 colNo;
    s32 mdlId;
    s32 endColNo;
    s32 endMdlId;
    HuVecF pos;

    this->w.route = frand() % 6;
    unused3 = 0;
    unused2 = 0;
    unused1 = 0;
    railNo = 0;
    postNo = 0;
    unused5 = 0;
    unused4 = 0;
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 4; col++) {
            fn_1_B510(this, lbl_1_rodata_1208[row * 4 + col], col, row);
            if (col > 0) {
                fn_1_B9FC(this, railNo++, postNo++, -1500.0f + 750.0f * col, -1500.0f + 750.0f * row, 180.0f);
            }
            if (row > 0) {
                fn_1_B9FC(this, railNo++, postNo++, -1125.0f + 750.0f * col, -1875.0f + 750.0f * row, 90.0f);
            }
            if (row == 0 && col == 3) {
                fn_1_B9FC(this, railNo++, postNo++, -1125.0f + 750.0f * col, -1875.0f + 750.0f * row, 90.0f);
            }
            if (row == 4 && col == 0) {
                fn_1_B9FC(this, railNo++, postNo++, -1125.0f + 750.0f * col, -1875.0f + 750.0f * (row + 1), 90.0f);
            }
        }
    }
    for (z = 0; z <= 5; z++) {
        for (x = 0; x <= 4; x++) {
            colNo = (z * 5) + x;
            colNo += 21;
            mdlId = M754_GameColMdlGet2(lbl_1_bss_0.game, colNo);
            pos.x = -1500.0f + 750.0f * x;
            pos.y = 0.0f;
            pos.z = -1875.0f + 750.0f * z;
            MgActorColMapMaskSet(colNo, 3);
            Hu3DModelPosSetV(mdlId, &pos);
            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
            no = x + z * 5;
            this->w.cell[no].mdlId = mdlId;
            this->w.cell[no].colNo = colNo;
            M754_VecStore(this->w.cell[no].pos, pos);
        }
    }
    {
        HuVecF endPos[4] = { { -1500.0f, 0.0f, -1575.0f }, { -1200.0f, 0.0f, 0.0f }, { 1500.0f, 0.0f, 1575.0f }, { 1200.0f, 0.0f, 0.0f } };
        float endRot[4] = { 0.0f, 90.0f, 180.0f, 270.0f };

        for (m = 0; m < 4; m++) {
            endColNo = m + 51;
            endMdlId = M754_GameColMdlGet2(lbl_1_bss_0.game, endColNo);
            MgActorColMapMaskSet(endColNo, 3);
            Hu3DModelPosSetV(endMdlId, &endPos[m]);
            Hu3DModelRotSet(endMdlId, 0.0f, endRot[m], 0.0f);
        }
    }
    {
        M754_PTMF state;

        state = lbl_1_data_1E0;
        this->state = state;
    }
}

/* Makes tile (col, row) of the given type. */
void fn_1_B510(M754_STAGE *this, s32 type, s32 col, s32 row)
{
    s32 no = col + row * 4;
    s16 mdlId;
    float rot;
    s16 colNo;

    if (no < 20) {
        s16 tmpl[3] = { 0, 1, 2 };
        HuVecF pos = { 0.0f, 0.0f, 0.0f };

        pos.x = -1125.0f + 750.0f * col;
        pos.z = -1500.0f + 750.0f * row;
        mdlId = Hu3DModelLink(this->w.tmplMdl[tmpl[type]]);
        rot = lbl_1_rodata_1258[this->w.route][no];
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelLayerSet(mdlId, 2);
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DModelRotSet(mdlId, 0.0f, rot, 0.0f);
        Hu3DModelCameraSet(mdlId, 3);
        this->w.tile[no].type = type;
        this->w.tile[no].mdlId[0] = mdlId;
        mdlId = Hu3DModelLink(this->w.tmplMdl[tmpl[type] + 4]);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelLayerSet(mdlId, 2);
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DModelRotSet(mdlId, 0.0f, rot, 0.0f);
        Hu3DModelCameraSet(mdlId, 3);
        this->w.tile[no].mdlId[1] = mdlId;
        colNo = no + 1;
        mdlId = M754_GameColMdlGet2(lbl_1_bss_0.game, colNo);
        MgActorColMapMaskSet(colNo, 3);
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DModelRotSet(mdlId, 0.0f, rot, 0.0f);
        Hu3DModelCameraSet(mdlId, 3);
        this->w.tile[no].mdlId[2] = mdlId;
        this->w.tile[no].colNo = colNo;
        M754_VecStore(this->w.tile[no].pos, pos);
        this->w.tile[no].baseRot = rot;
        {
            float speeds[3] = { 0.0f, 3.0f, 3.0f };

            this->w.tile[no].speed = !(frand() & 1) ? -speeds[type] : speeds[type];
        }
        {
            float waits[3] = { 0.0f, 0.5f, 0.5f };

            this->w.tile[no].waitTime = waits[type];
        }
        this->w.tile[no].state = (type == 1) ? 0 : 100;
        this->w.tile[no].col.active = TRUE;
        this->w.tile[no].col.group = lbl_1_rodata_1438[no];
        this->w.tile[no].col.type = 2;
        this->w.tile[no].col.mask = 0x300000;
        this->w.tile[no].col.hit = 0;
        this->w.tile[no].col.end.x = 200.0f;
        M754_VecStore(this->w.tile[no].col.pos, pos);
        this->w.tile[no].colObjNo = fn_1_6E74(lbl_1_bss_0.colman, &this->w.tile[no].col);
    }
}

/* Makes rail number railNo at (x, z). */
void fn_1_B9FC(M754_STAGE *this, s32 railNo, s32 postNo, float x, float z, float rot)
{
    s16 mdlId;

    if (railNo < 33) {
        HuVecF pos = { 0.0f, 0.0f, 0.0f };

        pos.x = x;
        pos.z = z;
        mdlId = Hu3DModelLink(this->w.tmplMdl[0]);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelLayerSet(mdlId, 2);
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DModelRotSet(mdlId, 0.0f, rot, 0.0f);
        Hu3DModelCameraSet(mdlId, 3);
        this->w.rail[railNo].mdlId[0] = mdlId;
        mdlId = Hu3DModelLink(this->w.tmplMdl[4]);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelLayerSet(mdlId, 2);
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DModelRotSet(mdlId, 0.0f, rot, 0.0f);
        Hu3DModelCameraSet(mdlId, 3);
        this->w.rail[railNo].mdlId[1] = mdlId;
        M754_VecStore(this->w.rail[railNo].pos, pos);
        this->w.rail[railNo].rot = rot;
    }
}

/* Makes post number no at (x, z) (no caller in this REL). */
void fn_1_BBC8(M754_STAGE *this, s32 no, float x, float z, float rot)
{
    s16 mdlId;

    if (no < 33) {
        mdlId = Hu3DModelLink(this->w.tmplMdl[3]);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelLayerSet(mdlId, 2);
        {
            HuVecF pos = { 0.0f, 0.0f, 0.0f };

            pos.x = x;
            pos.z = z;
            Hu3DModelPosSetV(mdlId, &pos);
            Hu3DModelRotSet(mdlId, 0.0f, rot, 0.0f);
            Hu3DModelCameraSet(mdlId, 3);
            this->w.post[no].mdlId = mdlId;
            M754_VecStore(this->w.post[no].pos, pos);
            this->w.post[no].rot = rot;
        }
    }
}

static inline HuVecF M754_PlayerPosGet(M754_PLAYER *player)
{
    return player->a.pos;
}

static inline float M754_Fabsf(float x)
{
    return fabs(x);
}

/* Turns the tiles and shows each model and collision only to the cameras near it. */
void fn_1_BD18(M754_STAGE *this)
{
    HuVecF playerPos[2];
    HuVecF dir;
    HuVecF tmp;
    float rot;
    float dist;
    s32 i;
    s32 j;
    s32 camBit;
    s32 mask;
    s32 p;
    s32 quarter;
    M754_PLAYER *player;

    for (p = 0; p < 2; p++) {
        player = lbl_1_bss_0.player[p];
        tmp = M754_PlayerPosGet(player);
        playerPos[p].x = tmp.x;
        playerPos[p].y = tmp.y;
        playerPos[p].z = tmp.z;
    }
    this->w.seF = FALSE;
    for (i = 0; i < 20; i++) {
        switch (this->w.tile[i].state) {
            case 0:
                rot = this->w.tile[i].rot + this->w.tile[i].speed;
                if (rot >= 90.0f) {
                    rot = 90.0f;
                    this->w.tile[i].timer = this->w.tile[i].waitTime;
                    this->w.tile[i].prevState = this->w.tile[i].state;
                    this->w.tile[i].state = 10;
                }
                else if (rot <= -90.0f) {
                    rot = -90.0f;
                    this->w.tile[i].timer = this->w.tile[i].waitTime;
                    this->w.tile[i].prevState = this->w.tile[i].state;
                    this->w.tile[i].state = 10;
                }
                this->w.tile[i].rot = rot;
                break;
            case 1:
                rot = this->w.tile[i].rot + this->w.tile[i].speed;
                if ((this->w.tile[i].speed < 0.0f && rot <= 0.0f) || (this->w.tile[i].speed > 0.0f && rot >= 0.0f)) {
                    rot = 0.0f;
                    this->w.tile[i].timer = this->w.tile[i].waitTime;
                    this->w.tile[i].prevState = this->w.tile[i].state;
                    this->w.tile[i].state = 10;
                }
                this->w.tile[i].rot = rot;
                break;
            case 10:
                if ((this->w.tile[i].timer -= 1.0f / 60.0f) < 0.0f) {
                    if (this->w.tile[i].prevState == 0) {
                        this->w.tile[i].speed *= -1.0f;
                    }
                    this->w.tile[i].state = this->w.tile[i].prevState ^ 1;
                    if (!this->w.seF) {
                        HuAudFXPlay(0x69A);
                        this->w.seF = TRUE;
                    }
                }
                break;
            case 100:
                rot = this->w.tile[i].rot + this->w.tile[i].speed;
                if (rot <= -360.0f) {
                    rot += 360.0f;
                }
                else if (rot >= 360.0f) {
                    rot -= 360.0f;
                }
                quarter = (s32)rot / 90;
                if (quarter != this->w.tile[i].quarter) {
                    rot = 90.0f * quarter;
                    this->w.tile[i].timer = this->w.tile[i].waitTime;
                    this->w.tile[i].prevState = this->w.tile[i].state;
                    this->w.tile[i].state = 110;
                }
                this->w.tile[i].rot = rot;
                this->w.tile[i].quarter = quarter;
                break;
            case 110:
                if ((this->w.tile[i].timer -= 1.0f / 60.0f) < 0.0f) {
                    this->w.tile[i].state = 100;
                    if (!this->w.seF) {
                        HuAudFXPlay(0x679);
                        this->w.seF = TRUE;
                    }
                }
                break;
        }
        rot = this->w.tile[i].baseRot + this->w.tile[i].rot;
        fn_1_2B80(&rot);
        Hu3DModelRotSet(this->w.tile[i].mdlId[0], 0.0f, rot, 0.0f);
        Hu3DModelRotSet(this->w.tile[i].mdlId[1], 0.0f, rot, 0.0f);
        Hu3DModelRotSet(this->w.tile[i].mdlId[2], 0.0f, rot, 0.0f);
        camBit = mask = 0;
        for (j = 0; j < 2; j++) {
            dist = M754_Fabsf(playerPos[j].x - this->w.tile[i].pos.x);
            if (dist < 2625.0f) {
                camBit |= 1 << j;
            }
            PSVECSubtract(&playerPos[j], &this->w.tile[i].pos, &dir);
            if (PSVECMag(&dir) < 375.0f) {
                mask |= 1 << j;
            }
        }
        Hu3DModelCameraSet(this->w.tile[i].mdlId[0], camBit);
        Hu3DModelCameraSet(this->w.tile[i].mdlId[1], camBit);
        MgActorColMapMaskSet(this->w.tile[i].colNo, mask);
    }
    for (i = 0; i < 33; i++) {
        camBit = 0;
        for (j = 0; j < 2; j++) {
            dist = M754_Fabsf(playerPos[j].x - this->w.rail[i].pos.x);
            if (dist < 2625.0f) {
                camBit |= 1 << j;
            }
        }
        Hu3DModelCameraSet(this->w.rail[i].mdlId[0], camBit);
        Hu3DModelCameraSet(this->w.rail[i].mdlId[1], camBit);
    }
    for (i = 0; i < 30; i++) {
        mask = 0;
        for (j = 0; j < 2; j++) {
            PSVECSubtract(&playerPos[j], &this->w.cell[i].pos, &dir);
            if (PSVECMag(&dir) < 562.5f) {
                mask |= 1 << j;
            }
        }
        MgActorColMapMaskSet(this->w.cell[i].colNo, mask);
    }
}

/* The stage's per-frame update: runs the current state. */
void fn_1_C5E8(M754_STAGE *this)
{
    if (fn_1_C6A8(&this->state)) {
        ((void (*)(M754_STAGE *))this->state.func)((M754_STAGE *)((u8 *)this + this->state.thisOfs));
    }
}

/* State: the tiles turn until the results. */
void fn_1_C630(M754_STAGE *this)
{
    fn_1_BD18(this);
    if (MgSeqModeGet() == 6) {
        M754_PTMF state;

        state = lbl_1_data_1EC;
        this->state = state;
    }
}

void fn_1_C6A4(M754_STAGE *this) { }
