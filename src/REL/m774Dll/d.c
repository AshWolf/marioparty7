#include "REL/nomath.h"
#include "REL/m774Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/mg/seqman.h"
#include "humath.h"

void Hu3DModelShadowMapReset(HU3D_MODELID modelId);

/* main.c */
s32 fn_1_1724(s32 no);
u32 fn_1_1774(u32 no);
u32 fn_1_1790(u32 no);
u32 fn_1_19D4(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz);
void fn_1_1BD8(u32 no, HuVecF *pos);
void fn_1_1C04(s32 no, HuVecF *pos);
s32 fn_1_1C50(u32 no);
void fn_1_1C68(u32 no, s32 a, s32 b);
/* b.c */
void fn_1_1F24(s32 mdlId, char *name, s32 flag);
u32 fn_1_3094(void);
s32 fn_1_52AC(s32 seNo, HuVecF *pos);
s32 fn_1_5C00(s32 dataNum);
s32 fn_1_5D08(s32 mdlId, s32 dataNum);
/* c.c */
void fn_1_7BF8(M774_PLAYER *player);
s32 fn_1_8240(M774_PLAYER *player);
s32 fn_1_8360(M774_PLAYER *player);
s32 fn_1_8714(M774_PLAYER *player);
void fn_1_8BA4(M774_PLAYER *player);
void fn_1_8BC0(M774_PLAYER *player, s32 motNo, float speed);
s32 fn_1_91D0(M774_COL *col, M774_COL *other);
void fn_1_9820(M774_PLAYER *player);
void fn_1_9854(M774_PLAYER *player, s32 mdlId);
float fn_1_9978(u32 no);
/* e.c */
void fn_1_EDB0(s32 no, HuVecF *pos, HuVecF *vel);
void fn_1_F1C4(HuVecF *pos, float size, float scale, float speed, u8 alpha);
/* f.c */
s32 fn_1_10F84(M774_COL *col);
s32 fn_1_10FFC(M774_COL *col);
/* d.c */
void fn_1_9B08(OMOBJ *obj);
void fn_1_9B34(OMOBJ *obj);
void fn_1_9B48(OMOBJMAN *objman, M774_OBJDATA *data);
void fn_1_9DA0(OMOBJ *obj);
void fn_1_9E7C(OMOBJ *obj, s32 motNo);
void fn_1_A658(OMOBJ *obj);
void fn_1_A728(OMOBJ *obj);
void fn_1_AAB4(OMOBJ *obj);
void fn_1_AB80(OMOBJ *obj);
void fn_1_ABD8(OMOBJ *obj);
void fn_1_B260(OMOBJ *obj);
void fn_1_B9D0(OMOBJ *obj);
void fn_1_BA60(OMOBJ *obj);
void fn_1_BB24(OMOBJ *obj);
void fn_1_BC34(OMOBJ *obj);
void fn_1_C030(OMOBJ *obj);
void fn_1_C134(OMOBJ *obj);
void fn_1_C520(OMOBJ *obj);
void fn_1_C70C(OMOBJ *obj);
s32 fn_1_C97C(M774_PLAYER *player);
void fn_1_CA88(OMOBJ *obj);
void fn_1_CCCC(OMOBJ *obj);
void fn_1_CD34(OMOBJ *obj);

/* A collision polygon's first 0x60 bytes, copied from a template */
typedef struct M774ColPolyInit_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    s32 axis;
    s32 init;
    s32 closed;
    float unk30;
    M774_COLSEG *seg;
    s32 segNum;
    HuVecF unk3C;
    HuVecF unk48;
    HuVecF unk54;
} M774_COLPOLYINIT;

/* A stage area: which kind and index of piece it covers, and its y and z extent */
typedef struct M774Area_s {
    s32 kind;
    s32 idx;
    float y0;
    float y1;
    float z0;
    float z1;
} M774_AREA;

/* One trap door model pair, seen from one camera */
typedef struct M774DoorMdl_s {
    s32 done;
    s32 open;
    s32 shadow;
    s32 mdlId[2];
} M774_DOORMDL;

/* A floor block: its type, a model pair per camera, and its collision */
typedef struct M774Block_s {
    s32 type;
    M774_DOORMDL mdl[2];
    HuVecF pos;
    M774_COLINIT col[2];
    M774_COLSEG seg[8];
} M774_BLOCK;

extern OMOBJ *lbl_1_bss_13F0[128];
extern OMOBJ *lbl_1_bss_15F0;
extern M774_COLINIT lbl_1_bss_4F0[16];
extern s32 lbl_1_bss_4E8[2];

M774_PLAYERPARAM lbl_1_data_26C = { 70.0f, 200.0f, 10.0f, 20.0f, -1.5f, 0, { { 3, 1.8f }, { 4, 1.2f } }, { 1, 5, 6 } };

M774_MOTDATA lbl_1_data_2A4[] = {
    { 0x980001, 0.2f, 0x40000001 },
    { 0x980004, 0.2f, 0 },
    { -1, 0.0f, 0 },
    { 0x980002, 0.2f, 0x40000001 },
    { 0x980003, 0.2f, 0x40000001 },
    { 0x980005, 0.2f, 0 },
    { 0x980006, 0.2f, 0 },
    { -2, 0.0f, 0 },
};

M774_OBJDATA lbl_1_data_304[] = {
    { 2, 1, 0, 0x0, 3, 0x40000001, 0, 0x980009, NULL, NULL, 0.0f, fn_1_A658 },
    { 2, 1, 0, 0x2, 3, 0x40000001, 0, 0x98000A, NULL, NULL, 0.0f, fn_1_A658 },
    { 2, 1, 0, 0x4, 3, 0x40000001, 0, 0x98000B, NULL, NULL, 0.0f, fn_1_A658 },
    { 2, 1, 0, 0x6, 3, 0x40000001, 0, 0x98000C, NULL, NULL, 0.0f, fn_1_A658 },
    { 2, 0, 0, 0x8, 3, 0x40000001, 0, 0x98000D, NULL, NULL, 0.0f, fn_1_A658 },
    { 1, 0, 3, 0x0, 3, 0x40000040, 0, 0x98000E, NULL, NULL, 0.0f, fn_1_A658 },
    { 1, 0, 1, 0x0, 0, 0x40000001, 0, 0x98000F, NULL, NULL, 0.0f, fn_1_A658 },
    { 1, 0, 2, 0x0, 7, 0x40000001, 0, 0x980010, NULL, NULL, 0.0f, fn_1_A658 },
    { 1, 0, 2, 0x4, 7, 0x40000001, 0, 0x980011, NULL, NULL, 0.0f, fn_1_A658 },
    { 1, 0, 7, 0x0, 3, 0x0, 0, -1, NULL, NULL, 0.0f, fn_1_AAB4 },
    { 1, 0, 8, 0x0, 3, 0x0, 0, -1, NULL, NULL, 0.0f, fn_1_ABD8 },
    { 4, 1, 4, 0x0, 3, 0x0, 0, 0x98001A, NULL, NULL, 0.0f, fn_1_B9D0 },
    { 2, 1, 5, 0x0, 0, 0x0, 0, 0x98001B, NULL, NULL, 0.0f, fn_1_BB24 },
    { 2, 1, 6, 0x0, 0, 0x0, 0, 0x98001C, NULL, NULL, 0.0f, fn_1_C030 },
    { 1, 0, 9, 0x0, 4, 0x0, 1, 0x980000, lbl_1_data_2A4, NULL, 0.0f, fn_1_C520 },
    { -1, 0, 0, 0x0, 0, 0x0, 0, 0, NULL, NULL, 0.0f, NULL },
};

M774_AREA lbl_1_data_5C4[] = {
    { 0, 0, 500.0f, -700.0f, -500.0f, 250.0f },
    { 0, 1, 500.0f, -700.0f, 2200.0f, 2750.0f },
    { 0, 2, 500.0f, -700.0f, 4700.0f, 5250.0f },
    { 0, 3, 500.0f, -700.0f, 7200.0f, 7750.0f },
    { 0, 4, 500.0f, -700.0f, 9700.0f, 11500.0f },
    { 3, 0, 500.0f, -700.0f, 9700.0f, 11500.0f },
    { 2, 0, 500.0f, -700.0f, -500.0f, 250.0f },
    { 2, 4, 500.0f, -700.0f, 9700.0f, 11500.0f },
    { -1, 0, 0.0f, 0.0f, 0.0f, 0.0f },
};

M774_COLSEG lbl_1_data_69C[6] = {
    { { -350.0f, 0.0f, 250.0f }, 1 },
    { { -420.0f, 0.0f, 250.0f }, 1 },
    { { -420.0f, 0.0f, -400.0f }, 1 },
    { { 420.0f, 0.0f, -400.0f }, 1 },
    { { 420.0f, 0.0f, 250.0f }, 1 },
    { { 350.0f, 0.0f, 250.0f }, 0 },
};

M774_COLSEG lbl_1_data_7BC[2] = {
    { { 150.0f, 0.0f, 250.0f }, 1 },
    { { -150.0f, 0.0f, 250.0f }, 0 },
};

M774_COLSEG lbl_1_data_81C[4] = {
    { { -350.0f, 0.0f, 2750.0f }, 1 },
    { { -420.0f, 0.0f, 2750.0f }, 1 },
    { { -420.0f, 0.0f, 2200.0f }, 1 },
    { { -350.0f, 0.0f, 2200.0f }, 0 },
};

M774_COLSEG lbl_1_data_8DC[2] = {
    { { -150.0f, 0.0f, 2200.0f }, 1 },
    { { 150.0f, 0.0f, 2200.0f }, 0 },
};

M774_COLSEG lbl_1_data_93C[4] = {
    { { 350.0f, 0.0f, 2200.0f }, 1 },
    { { 420.0f, 0.0f, 2200.0f }, 1 },
    { { 420.0f, 0.0f, 2750.0f }, 1 },
    { { 350.0f, 0.0f, 2750.0f }, 0 },
};

M774_COLSEG lbl_1_data_9FC[2] = {
    { { 150.0f, 0.0f, 2750.0f }, 1 },
    { { -150.0f, 0.0f, 2750.0f }, 0 },
};

M774_COLSEG lbl_1_data_A5C[4] = {
    { { -350.0f, 0.0f, 5250.0f }, 1 },
    { { -420.0f, 0.0f, 5250.0f }, 1 },
    { { -420.0f, 0.0f, 4700.0f }, 1 },
    { { -350.0f, 0.0f, 4700.0f }, 0 },
};

M774_COLSEG lbl_1_data_B1C[2] = {
    { { -150.0f, 0.0f, 4700.0f }, 1 },
    { { 150.0f, 0.0f, 4700.0f }, 0 },
};

M774_COLSEG lbl_1_data_B7C[4] = {
    { { 350.0f, 0.0f, 4700.0f }, 1 },
    { { 420.0f, 0.0f, 4700.0f }, 1 },
    { { 420.0f, 0.0f, 5250.0f }, 1 },
    { { 350.0f, 0.0f, 5250.0f }, 0 },
};

M774_COLSEG lbl_1_data_C3C[2] = {
    { { 150.0f, 0.0f, 5250.0f }, 1 },
    { { -150.0f, 0.0f, 5250.0f }, 0 },
};

M774_COLSEG lbl_1_data_C9C[4] = {
    { { -350.0f, 0.0f, 7750.0f }, 1 },
    { { -420.0f, 0.0f, 7750.0f }, 1 },
    { { -420.0f, 0.0f, 7200.0f }, 1 },
    { { -350.0f, 0.0f, 7200.0f }, 0 },
};

M774_COLSEG lbl_1_data_D5C[2] = {
    { { -150.0f, 0.0f, 7200.0f }, 1 },
    { { 150.0f, 0.0f, 7200.0f }, 0 },
};

M774_COLSEG lbl_1_data_DBC[4] = {
    { { 350.0f, 0.0f, 7200.0f }, 1 },
    { { 420.0f, 0.0f, 7200.0f }, 1 },
    { { 420.0f, 0.0f, 7750.0f }, 1 },
    { { 350.0f, 0.0f, 7750.0f }, 0 },
};

M774_COLSEG lbl_1_data_E7C[2] = {
    { { 150.0f, 0.0f, 7750.0f }, 1 },
    { { -150.0f, 0.0f, 7750.0f }, 0 },
};

M774_COLSEG lbl_1_data_EDC[4] = {
    { { 350.0f, 0.0f, 9700.0f }, 1 },
    { { 350.0f, 0.0f, 11500.0f }, 1 },
    { { -350.0f, 0.0f, 11500.0f }, 1 },
    { { -350.0f, 0.0f, 9700.0f }, 0 },
};

M774_COLSEG lbl_1_data_F9C[2] = {
    { { -150.0f, 0.0f, 9700.0f }, 1 },
    { { 150.0f, 0.0f, 9700.0f }, 0 },
};

M774_COLSEG *lbl_1_data_FFC[] = {
    lbl_1_data_69C, lbl_1_data_7BC, lbl_1_data_81C, lbl_1_data_8DC,
    lbl_1_data_93C, lbl_1_data_9FC, lbl_1_data_A5C, lbl_1_data_B1C,
    lbl_1_data_B7C, lbl_1_data_C3C, lbl_1_data_C9C, lbl_1_data_D5C,
    lbl_1_data_DBC, lbl_1_data_E7C, lbl_1_data_EDC, lbl_1_data_F9C,
};

s32 lbl_1_data_103C[2] = { 0, 1 };
s32 lbl_1_data_1044[2] = { 0, 1 };
s32 lbl_1_data_104C[2] = { 0, 1 };
s32 lbl_1_data_1054[2] = { 0, 1 };

s32 *lbl_1_data_105C[] = { lbl_1_data_103C, lbl_1_data_1044, lbl_1_data_104C, lbl_1_data_1054 };

static const HuVecF lbl_1_rodata_410[2] = { { -250.0f, 0.0f, 250.0f }, { 250.0f, 0.0f, 250.0f } };
static const HuVecF lbl_1_rodata_428[2] = { { -250.0f, 0.0f, 2750.0f }, { 250.0f, 0.0f, 2750.0f } };
static const HuVecF lbl_1_rodata_440[2] = { { -250.0f, 0.0f, 5250.0f }, { 250.0f, 0.0f, 5250.0f } };
static const HuVecF lbl_1_rodata_458[2] = { { -250.0f, 0.0f, 7750.0f }, { 250.0f, 0.0f, 7750.0f } };

const HuVecF *lbl_1_data_106C[] = { lbl_1_rodata_410, lbl_1_rodata_428, lbl_1_rodata_440, lbl_1_rodata_458 };

static const M774_COLSEG lbl_1_rodata_480[2] = {
    { { -100.0f, 0.0f, 1950.0f }, 1 },
    { { -100.0f, 0.0f, 0.0f }, 0 },
};

static const M774_COLSEG lbl_1_rodata_4E0[2] = {
    { { 100.0f, 0.0f, 0.0f }, 1 },
    { { 100.0f, 0.0f, 1950.0f }, 0 },
};

static const M774_COLSEG lbl_1_rodata_540[4] = {
    { { 100.0f, 0.0f, 0.0f }, 1 },
    { { 100.0f, 0.0f, 1180.0f }, 1 },
    { { -100.0f, 0.0f, 1180.0f }, 1 },
    { { -100.0f, 0.0f, 0.0f }, 0 },
};

static const M774_COLSEG lbl_1_rodata_600[4] = {
    { { -100.0f, 0.0f, 1950.0f }, 1 },
    { { -100.0f, 0.0f, 1390.0f }, 1 },
    { { 100.0f, 0.0f, 1390.0f }, 1 },
    { { 100.0f, 0.0f, 1950.0f }, 0 },
};

static const M774_COLSEG lbl_1_rodata_6C0[4] = {
    { { 100.0f, 0.0f, 0.0f }, 1 },
    { { 100.0f, 0.0f, 844.0f }, 1 },
    { { -100.0f, 0.0f, 844.0f }, 1 },
    { { -100.0f, 0.0f, 0.0f }, 0 },
};

static const M774_COLSEG lbl_1_rodata_780[4] = {
    { { -100.0f, 0.0f, 1950.0f }, 1 },
    { { -100.0f, 0.0f, 1054.0f }, 1 },
    { { 100.0f, 0.0f, 1054.0f }, 1 },
    { { 100.0f, 0.0f, 1950.0f }, 0 },
};

static const M774_COLSEG lbl_1_rodata_840[4] = {
    { { 100.0f, 0.0f, 0.0f }, 1 },
    { { 100.0f, 0.0f, 517.0f }, 1 },
    { { -100.0f, 0.0f, 517.0f }, 1 },
    { { -100.0f, 0.0f, 0.0f }, 0 },
};

static const M774_COLSEG lbl_1_rodata_900[4] = {
    { { -100.0f, 0.0f, 1950.0f }, 1 },
    { { -100.0f, 0.0f, 727.0f }, 1 },
    { { 100.0f, 0.0f, 727.0f }, 1 },
    { { 100.0f, 0.0f, 1950.0f }, 0 },
};

const M774_COLSEG *lbl_1_data_107C[] = { lbl_1_rodata_480, lbl_1_rodata_4E0 };
const M774_COLSEG *lbl_1_data_1084[] = { lbl_1_rodata_540, lbl_1_rodata_600 };
const M774_COLSEG *lbl_1_data_108C[] = { lbl_1_rodata_6C0, lbl_1_rodata_780 };
const M774_COLSEG *lbl_1_data_1094[] = { lbl_1_rodata_840, lbl_1_rodata_900 };

const M774_COLSEG **lbl_1_data_109C[] = { lbl_1_data_107C, lbl_1_data_1084, lbl_1_data_108C, lbl_1_data_1094 };

static const s32 lbl_1_rodata_9C0[2] = { 2, 2 };
static const s32 lbl_1_rodata_9C8[2] = { 4, 4 };
static const s32 lbl_1_rodata_9D0[2] = { 4, 4 };
static const s32 lbl_1_rodata_9D8[2] = { 4, 4 };

const s32 *lbl_1_data_10AC[] = { lbl_1_rodata_9C0, lbl_1_rodata_9C8, lbl_1_rodata_9D0, lbl_1_rodata_9D8 };

s32 lbl_1_data_10BC[2] = { 0x750, 0x751 };

float lbl_1_data_10C4[5] = { -100.0f, 2475.0f, 4975.0f, 7475.0f, 11000.0f };

void fn_1_9A1C(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M774_OBJDATA *data;
    for (list = lbl_1_bss_13F0, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_9B08);
    lbl_1_bss_15F0 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_304; data->num != -1; data++) {
        fn_1_9B48(objman, data);
    }
}

void fn_1_9B04(void) { }

void fn_1_9B08(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    obj->objFunc = fn_1_9B34;
}

void fn_1_9B34(OMOBJ *obj)
{
    s32 *work = obj->data;
}

void fn_1_9B48(OMOBJMAN *objman, M774_OBJDATA *data)
{
    s32 motId;
    s32 i;
    M774_MOTDATA *mot;
    M774_PLAYER *player;
    s32 mdlId;
    M774_OBJWORK *work;
    OMOBJ *obj;
    s32 j;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 7, 0, data->func);
        fn_1_9DA0(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M774_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M774_OBJWORK));
        obj->stat |= 0x100;
        player = &work->player;
        work->data = data;
        work->no = data->noBase + i;
        player->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 7; j++) {
            obj->mtnId[j] = -1;
        }
        if (data->dataNum >= 0) {
            if (data->local) {
                mdlId = fn_1_5C00(data->dataNum);
            }
            else {
                mdlId = Hu3DModelCreateData(data->dataNum);
            }
        }
        else {
            mdlId = -1;
        }
        obj->mdlId[0] = mdlId;
        mot = data->mot;
        if (mot != NULL) {
            for (j = 0; j < 7; j++, mot++) {
                motId = mot->dataNum;
                if (motId == -2) {
                    break;
                }
                if (motId != -1) {
                    obj->mtnId[j] = fn_1_5D08(mdlId, motId);
                }
            }
        }
        if (data->pos != NULL) {
            player->pos = *data->pos;
        }
        work->basePos = player->pos;
        player->rot.y = data->rotY;
        if (mdlId >= 0) {
            Hu3DModelLayerSet(mdlId, data->layer);
            Hu3DModelAttrSet(mdlId, data->attr);
            switch (data->shadow) {
                case 1:
                    Hu3DModelShadowSet(mdlId);
                    break;
                case 2:
                    Hu3DModelShadowMapSet(mdlId);
                    break;
            }
        }
    }
}

void fn_1_9DA0(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_13F0, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_9DF4(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M774_OBJWORK *work;
    for (list = lbl_1_bss_13F0, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->data->kind == kind && work->no == no) {
                return obj;
            }
        }
    }
    return NULL;
}

void fn_1_9E7C(OMOBJ *obj, s32 motNo)
{
    M774_PLAYER *player;
    M774_MOTDATA *mot;
    u32 attr;
    M774_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 7) {
        motId = obj->mtnId[motNo];
        work->time = 0;
        player->motTime = 0;
        if (motId == -1) {
            player->motNo = -1;
        }
        else {
            mdlId = obj->mdlId[0];
            mot = &work->data->mot[motNo];
            attr = mot->attr;
            player->motAttr = attr;
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_1724(4)) {
                Hu3DMotionSet(mdlId, motId);
                Hu3DModelAttrSet(mdlId, attr);
            }
            else {
                attr &= ~0x40000001;
                Hu3DMotionShiftSet(mdlId, motId, 0.0f, 60.0f * mot->shift, attr);
            }
            if (attr & 0x40000004) {
                Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
            }
            player->motNo = motNo;
        }
    }
}

static inline s32 M774ObjMotEndCheck(OMOBJ *obj)
{
    M774_PLAYER *player;
    s32 mdlId;
    M774_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (player->motNo == -1) {
        return 1;
    }
    if (Hu3DMotionEndCheck(mdlId) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        return 1;
    }
    return 0;
}

s32 fn_1_9FE4(OMOBJ *obj)
{
    M774_PLAYER *player;
    s32 mdlId;
    M774_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (player->motNo == -1) {
        return 1;
    }
    if (Hu3DMotionEndCheck(mdlId) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        return 1;
    }
    return 0;
}

void fn_1_A078(OMOBJ *obj)
{
    M774_PLAYER *player;
    s32 mdlId;
    M774_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->motAttr & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->motAttr &= ~0x40000001;
    }
    if (player->motWait) {
        if (M774ObjMotEndCheck(obj)) {
            player->motWait = 0;
        }
    }
}

void fn_1_A178(OMOBJ *obj)
{
    s32 mdlId;
    M774_OBJWORK *work;
    M774_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.x = fmodf(player->rot.x, 360);
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.z = fmodf(player->rot.z, 360);
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_A2E8(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot)
{
    HSF_OBJECT *hsfObj = Hu3DModelObjPtrGet(mdlId, name);
    if (hsfObj != NULL) {
        if (pos != NULL) {
            pos->x = hsfObj->mesh.base.pos.x;
            pos->y = hsfObj->mesh.base.pos.y;
            pos->z = hsfObj->mesh.base.pos.z;
        }
        if (rot != NULL) {
            rot->x = hsfObj->mesh.base.rot.x;
            rot->y = hsfObj->mesh.base.rot.y;
            rot->z = hsfObj->mesh.base.rot.z;
        }
    }
}

void fn_1_A394(OMOBJ *obj) { }
static const HuVecF lbl_1_rodata_2FC[8] = {
    { 0.0f, 0.0f, -1.0f },
    { 0.0f, 0.0f, -0.4f },
    { 0.0f, 0.0f, 0.4f },
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, 1.0f, -1.0f },
    { 0.0f, -1.0f, -1.0f },
    { 0.0f, 1.0f, 1.0f },
    { 0.0f, -1.0f, 1.0f },
};

static inline s32 M774OnScreen(s32 bit, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, bit, &out);
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

static inline s32 M774OnScreenAny(s32 bit, HuVecF *pos, float a, float b)
{
    const HuVecF *ofs;
    s32 num;
    s32 i;
    HuVecF tmp;
    for (ofs = lbl_1_rodata_2FC, num = 8, i = 0; i < num; i++, ofs++) {
        tmp.x = pos->x;
        tmp.y = pos->y + ofs->y * a;
        tmp.z = pos->z + ofs->z * b;
        if (M774OnScreen(bit, &tmp)) {
            return 1;
        }
    }
    return 0;
}

static inline u32 M774OnScreenBits(u32 bits, HuVecF *pos, float a, float b)
{
    u32 bit;
    s32 i;
    bit = 1;
    bits &= fn_1_3094();
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & bits) {
            if (!M774OnScreenAny(bit, pos, a, b)) {
                bits &= ~bit;
            }
        }
    }
    return bits;
}

s32 fn_1_A398(s32 bit, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, bit, &out);
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

s32 fn_1_A414(s32 bit, HuVecF *pos, float a, float b)
{
    const HuVecF *ofs;
    s32 num;
    s32 i;
    HuVecF tmp;
    for (ofs = lbl_1_rodata_2FC, num = 8, i = 0; i < num; i++, ofs++) {
        tmp.x = pos->x;
        tmp.y = pos->y + ofs->y * a;
        tmp.z = pos->z + ofs->z * b;
        if (M774OnScreen(bit, &tmp)) {
            return 1;
        }
    }
    return 0;
}

u32 fn_1_A518(u32 bits, HuVecF *pos, float a, float b)
{
    u32 bit;
    s32 i;
    bit = 1;
    bits &= fn_1_3094();
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & bits) {
            if (!M774OnScreenAny(bit, pos, a, b)) {
                bits &= ~bit;
            }
        }
    }
    return bits;
}

void fn_1_A658(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    Hu3DModelAttrSet(mdlId, 0x4000);
    if (work->data->kind == 0) {
        player->camBit = fn_1_1774(work->no % 2);
        Hu3DModelCameraSet(mdlId, player->camBit);
    }
    else {
        player->camBit = 0xFFFF;
    }
    if (work->no == 0) {
        fn_1_1F24(mdlId, NULL, 1);
    }
    obj->objFunc = fn_1_A728;
}

void fn_1_A728(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    s32 idx;
    s32 shadow;
    M774_AREA *area;
    float w;
    float h;
    HuVecF pos;
    s32 camNo;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    idx = work->no;
    if (work->data->kind == 0) {
        idx = work->no / 2;
    }
    if (work->data->kind == 0) {
        camNo = work->no % 2;
        fn_1_1C04(camNo, &pos);
        for (area = lbl_1_data_5C4; area->kind >= 0; area++) {
            if (work->data->kind == area->kind && idx == area->idx) {
                shadow = 1;
                if (pos.z < area->z0 - 200.0) {
                    shadow = 0;
                }
                if (pos.z > 200.0 + area->z1) {
                    shadow = 0;
                }
                if (shadow != work->shadowOn) {
                    if (shadow) {
                        Hu3DModelShadowMapSet(mdlId);
                    }
                    else {
                        Hu3DModelShadowMapReset(mdlId);
                    }
                    work->shadowOn = shadow;
                }
                break;
            }
        }
    }
    if (fn_1_1724(3)) {
        Hu3DModelCameraSet(mdlId, player->camBit & 1);
        return;
    }
    for (area = lbl_1_data_5C4; area->kind >= 0; area++) {
        if (work->data->kind == area->kind && idx == area->idx) {
            pos.x = 0.0f;
            pos.y = (area->y0 + area->y1) / 2.0f;
            pos.z = (area->z0 + area->z1) / 2.0f;
            w = 0.5 * (area->y0 - area->y1);
            h = 0.6 * (area->z1 - area->z0);
            {
                u32 bits = M774OnScreenBits(player->camBit, &pos, w, h);
                Hu3DModelCameraSet(mdlId, bits);
            }
            break;
        }
    }
}

void fn_1_AAB4(OMOBJ *obj)
{
    static const M774_COLPOLYINIT colInit = { 1, 0x2F, 1, 0, 11, NULL, NULL, NULL, 0, 1, 0, 0, 0.5f };
    M774_COLINIT *col;
    s32 i;
    col = lbl_1_bss_4F0;
    memset(col, 0, sizeof(lbl_1_bss_4F0));
    for (i = 0; i < 16; i++) {
        *(M774_COLPOLYINIT *)col = colInit;
        col->col.no += i;
        col->col.u.poly.seg = lbl_1_data_FFC[i];
        fn_1_10FFC(&(col++)->col);
    }
    obj->objFunc = fn_1_AB80;
}

void fn_1_AB80(OMOBJ *obj) { }

static const s32 lbl_1_rodata_3E0[4] = { 0x980012, 0x980014, 0x980016, 0x980018 };
static const s32 lbl_1_rodata_3F0[4] = { 0x980013, 0x980015, 0x980017, 0x980019 };
static const float lbl_1_rodata_400[4] = { 0.0f, 1285.0f, 949.0f, 622.0f };
static const s32 lbl_1_rodata_470[4] = { 2, 2, 2, 2 };

static inline s32 M774BlockNum(void)
{
    const s32 *num;
    s32 i;
    s32 total;
    for (num = lbl_1_rodata_470, total = 0, i = 0; i < 4; i++) {
        total += *num++;
    }
    return total;
}

s32 fn_1_AB84(void)
{
    const s32 *num;
    s32 i;
    s32 total;
    for (num = lbl_1_rodata_470, total = 0, i = 0; i < 4; i++) {
        total += *num++;
    }
    return total;
}

static const s32 lbl_1_rodata_9E0[4] = { 2, 2, 2, 2 };

void fn_1_ABD8(OMOBJ *obj)
{
    static const M774_COLPOLYINIT colInit = { 1, 0x4F, 2, 0, 11, NULL, NULL, NULL, 0, 1, 0, 0, 0.5f };
    s32 order[4] = { 0, 1, 2, 3 };
    M774_OBJWORK *work;
    s32 num;
    s32 size;
    M774_BLOCK *block;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 no;
    s32 tmp;
    s32 group;
    s32 *types;
    s32 segNum;
    const M774_COLSEG **segSrc;
    M774_COLINIT *col;
    M774_COLSEG *seg;
    M774_DOORMDL *mdl;
    HuVecF *pos;
    u32 camBit;
    s32 mdlId;
    work = obj->data;
    num = M774BlockNum();
    no = 0;
    size = num * sizeof(M774_BLOCK);
    block = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->blocks = block;
    memset(block, 0, size);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_4E8[i] = 0;
    }
    order[0] = (s32)(3.0 * M774_RANDF()) + 1;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            k = 4.0 * M774_RANDF();
            tmp = order[j];
            order[j] = order[k];
            order[k] = tmp;
        }
    }
    for (group = 0; group < 4; group++) {
        types = lbl_1_data_105C[group];
        for (j = 0; j < lbl_1_rodata_470[group]; j++) {
            types[j] = 0;
        }
        types[0] = order[group];
        for (i = 0; i < 5; i++) {
            for (j = 0; j < lbl_1_rodata_470[group]; j++) {
                k = M774_RANDF() * lbl_1_rodata_470[group];
                tmp = types[j];
                types[j] = types[k];
                types[k] = tmp;
            }
        }
        for (n = 0; n < lbl_1_rodata_470[group]; n++) {
            block->type = types[n];
            block->pos = lbl_1_data_106C[group][n];
            pos = &block->pos;
            for (j = 0; j < 2; j++) {
                camBit = fn_1_1774(j);
                mdl = &block->mdl[j];
                mdl->done = 0;
                mdl->open = 0;
                mdl->shadow = 0;
                mdlId = fn_1_5C00(lbl_1_rodata_3E0[block->type]);
                mdl->mdlId[0] = mdlId;
                Hu3DModelCameraSet(mdlId, camBit);
                Hu3DModelLayerSet(mdlId, 3);
                Hu3DModelPosSetV(mdlId, pos);
                Hu3DModelAttrSet(mdlId, 0x4000);
                Hu3DModelAttrSet(mdlId, 0x40000002);
                mdlId = fn_1_5C00(lbl_1_rodata_3F0[block->type]);
                mdl->mdlId[1] = mdlId;
                Hu3DModelCameraSet(mdlId, camBit);
                Hu3DModelLayerSet(mdlId, 0);
                Hu3DModelPosSetV(mdlId, pos);
                Hu3DModelAttrSet(mdlId, 0x4000);
                Hu3DModelAttrSet(mdlId, 0x40000002);
                if (block->type != 0) {
                    Hu3DMotionStartEndSet(mdl->mdlId[0], 0.0f, 31.0f);
                    Hu3DMotionStartEndSet(mdl->mdlId[1], 0.0f, 31.0f);
                }
            }
            col = block->col;
            seg = block->seg;
            segSrc = lbl_1_data_109C[block->type];
            for (i = 0; i < lbl_1_rodata_9E0[block->type]; i++) {
                const M774_COLSEG *src = *segSrc++;
                segNum = lbl_1_data_10AC[block->type][i];
                *(M774_COLPOLYINIT *)col = colInit;
                col->col.no += no;
                col->col.u.poly.seg = seg;
                memcpy(seg, src, segNum * sizeof(M774_COLSEG));
                for (k = 0; k < segNum; k++, seg++) {
                    PSVECAdd(&seg->pos, pos, &seg->pos);
                }
                fn_1_10FFC(&(col++)->col);
            }
            no++;
            block++;
        }
    }
    obj->objFunc = fn_1_B260;
}

void fn_1_B260(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_BLOCK *block;
    M774_DOORMDL *mdl;
    s32 num;
    s32 i;
    s32 j;
    s32 mdlId0;
    s32 mdlId1;
    s32 open;
    s32 shadow;
    u32 camBit;
    float dz;
    float z;
    HuVecF pos;
    work = obj->data;
    block = work->blocks;
    num = M774BlockNum();
    for (i = 0; i < 2; i++) {
        lbl_1_bss_4E8[i] = 0;
    }
    if (fn_1_1724(3)) {
        for (i = 0; i < num; i++, block++) {
            for (j = 0; j < 2; j++) {
                mdl = &block->mdl[j];
                Hu3DModelAttrSet(mdl->mdlId[0], 1);
                Hu3DModelAttrSet(mdl->mdlId[1], 1);
            }
        }
        return;
    }
    for (i = 0; i < num; i++, block++) {
        for (j = 0; j < 2; j++) {
            mdl = &block->mdl[j];
            mdlId0 = mdl->mdlId[0];
            mdlId1 = mdl->mdlId[1];
            pos = block->pos;
            pos.y -= 300.0;
            pos.z += 975.0;
            camBit = M774OnScreenBits(fn_1_1774(j), &pos, 400.0f, 1170.0f);
            Hu3DModelCameraSet(mdlId0, camBit);
            Hu3DModelCameraSet(mdlId1, camBit);
            fn_1_1C04(j, &pos);
            open = 1;
            shadow = 1;
            if (fabs(pos.x - block->pos.x) > 250.0) {
                open = 0;
                shadow = 0;
            }
            dz = fabs(pos.z - ((975.0 + block->pos.z) - 30.0));
            if (dz > 905.0) {
                open = 0;
            }
            if (dz > 1175.0) {
                shadow = 0;
            }
            if (fn_1_9978(j) < 0.5) {
                open = 0;
            }
            if (shadow != mdl->shadow) {
                if (shadow) {
                    Hu3DModelShadowMapSet(mdlId0);
                }
                else {
                    Hu3DModelShadowMapReset(mdlId0);
                }
                mdl->shadow = shadow;
            }
            if (block->type != 0 && !mdl->done && !mdl->open) {
                z = block->pos.z + lbl_1_rodata_400[block->type];
                if (fabs(pos.x - block->pos.x) < 250.0 && fabs(pos.z - z) < 210.0) {
                    lbl_1_bss_4E8[j] = 1;
                    Hu3DMotionStartEndSet(mdlId0, 32.0f, 81.0f);
                    Hu3DMotionStartEndSet(mdlId1, 32.0f, 81.0f);
                    Hu3DMotionTimeSet(mdlId0, 32.0f);
                    Hu3DMotionTimeSet(mdlId1, 32.0f);
                    Hu3DModelAttrReset(mdlId0, 0x40000003);
                    Hu3DModelAttrReset(mdlId1, 0x40000003);
                    mdl->open = 1;
                    HuAudFXPlay(lbl_1_data_10BC[j]);
                }
            }
            if (mdl->open && Hu3DMotionEndCheck(mdlId0)) {
                Hu3DMotionStartEndSet(mdlId0, 82.0f, 114.0f);
                Hu3DMotionStartEndSet(mdlId1, 82.0f, 114.0f);
                Hu3DMotionTimeSet(mdlId0, 82.0f);
                Hu3DMotionTimeSet(mdlId1, 82.0f);
                Hu3DModelAttrSet(mdlId0, 0x40000002);
                Hu3DModelAttrSet(mdlId1, 0x40000002);
                mdl->open = 0;
                mdl->done = 1;
            }
            if (!mdl->open) {
                if (open) {
                    Hu3DModelAttrReset(mdlId0, 0x40000002);
                    Hu3DModelAttrReset(mdlId1, 0x40000002);
                    Hu3DModelAttrSet(mdlId0, 0x40000001);
                    Hu3DModelAttrSet(mdlId1, 0x40000001);
                }
                else {
                    Hu3DModelAttrReset(mdlId0, 0x40000001);
                    Hu3DModelAttrReset(mdlId1, 0x40000001);
                }
            }
        }
    }
}

void fn_1_B9D0(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    const HuVecF *pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    pos = lbl_1_data_106C[work->no];
    player->pos.x = 0.0f;
    player->pos.y = pos->y;
    player->pos.z = pos->z;
    Hu3DModelPosSetV(mdlId, &player->pos);
    obj->objFunc = fn_1_BA60;
}

void fn_1_BA60(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    u32 camBit;
    HuVecF ofs;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    ofs.x = player->pos.x;
    ofs.y = player->pos.y - 150.0;
    ofs.z = player->pos.x - 300.0;
    camBit = fn_1_19D4(fn_1_3094(), &player->pos, NULL, 500.0f, 200.0f, 350.0f);
    Hu3DModelCameraSet(mdlId, camBit);
}

void fn_1_BB24(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    s32 idx;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    idx = work->no * 2;
    player->pos.x = 750.0 * M774_RANDS();
    player->pos.y = -420.0f;
    player->pos.z = 1150.0 + lbl_1_data_106C[idx]->z;
    player->rot.z = 90.0f;
    obj->objFunc = fn_1_BC34;
}

static inline void M774ObjModelSet(OMOBJ *obj)
{
    s32 mdlId;
    M774_OBJWORK *work;
    M774_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.x = fmodf(player->rot.x, 360);
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.z = fmodf(player->rot.z, 360);
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_BC34(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    u32 camBit;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->pos.x += 2.0;
    if (player->pos.x > 1200.0) {
        player->pos.x = -1200.0f;
    }
    player->rot.x = 8.0 * HuSin(work->wave1);
    player->rot.z = 90.0 + 8.0 * HuSin(work->wave2);
    work->wave1 = fmodf(2.5 + work->wave1, 360);
    work->wave2 = fmodf(2.0 + work->wave2, 360);
    camBit = fn_1_19D4(fn_1_3094(), &player->pos, NULL, 200.0f, 200.0f, 200.0f);
    Hu3DModelCameraSet(mdlId, camBit);
    if (--work->timer <= 0) {
        work->timer = 45.0 + 6.0 * M774_RANDF();
        fn_1_F1C4(&player->pos, 70.0f, 1.0f, 0.03f, 0x80);
    }
    M774ObjModelSet(obj);
}

void fn_1_C030(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    s32 idx;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    idx = work->no * 2 + 1;
    player->pos.x = 750.0 * M774_RANDS();
    player->pos.y = -420.0f;
    player->pos.z = 1150.0 + lbl_1_data_106C[idx]->z;
    obj->objFunc = fn_1_C134;
}

void fn_1_C134(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    u32 camBit;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->pos.x += 2.0;
    if (player->pos.x > 1200.0) {
        player->pos.x = -1200.0f;
    }
    player->rot.x = 8.0 * HuSin(work->wave1);
    player->rot.z = 4.0 * HuSin(work->wave2);
    work->wave1 = fmodf(2.5 + work->wave1, 360);
    work->wave2 = fmodf(2.0 + work->wave2, 360);
    camBit = fn_1_19D4(fn_1_3094(), &player->pos, NULL, 200.0f, 200.0f, 200.0f);
    Hu3DModelCameraSet(mdlId, camBit);
    if (--work->timer <= 0) {
        work->timer = 45.0 + 6.0 * M774_RANDF();
        fn_1_F1C4(&player->pos, 70.0f, 1.0f, 0.03f, 0x80);
    }
    M774ObjModelSet(obj);
}

void fn_1_C520(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    M774_PLAYERPARAM *param;
    M774_COL *col;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    mdlId = obj->mdlId[0];
    obj->work[0] = 1;
    player->no = 1;
    player->unkF4 = 0;
    player->idx = 1;
    player->com = 1;
    player->comDif = 4;
    player->camBit = fn_1_1774(player->no);
    Hu3DModelCameraSet(mdlId, player->camBit);
    player->param = lbl_1_data_26C;
    col = &player->col;
    col->flags = 1;
    col->mask = fn_1_1790(player->no) | 0x80 | 0x60;
    col->id = 3;
    col->no = 0;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_CD34;
    col->u.actor.hook = (M774_COLHOOK)fn_1_91D0;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.radius = param->radius;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = player->param.height;
    col->u.actor.weight = 0.0f;
    fn_1_10F84(col);
    fn_1_7BF8(player);
    work->basePos = player->pos;
    fn_1_1C68(obj->work[0], player->no, 15);
    fn_1_9E7C(obj, 0);
    obj->objFunc = fn_1_C70C;
}

static inline void M774ObjMotUpdate(OMOBJ *obj)
{
    M774_PLAYER *player;
    s32 mdlId;
    M774_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->motAttr & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->motAttr &= ~0x40000001;
    }
    if (player->motWait) {
        if (M774ObjMotEndCheck(obj)) {
            player->motWait = 0;
        }
    }
}

void fn_1_C70C(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 idx;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    idx = work->no & 1;
    mdlId = obj->mdlId[0];
    fn_1_9820(player);
    fn_1_8BA4(player);
    player->motEnd = M774ObjMotEndCheck(obj);
    switch (work->seq) {
        case 0:
            if (fn_1_8240(player)) {
                work->seq++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_8360(player)) {
                work->seq++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_8714(player)) {
                work->seq++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_C97C(player)) {
                work->seq++;
                player->mode = 0;
            }
            break;
    }
    fn_1_CCCC(obj);
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    M774ObjMotUpdate(obj);
    fn_1_CA88(obj);
}

s32 fn_1_C97C(M774_PLAYER *player)
{
    M774_PLAYERPARAM *param;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_1C50(player->no) >= 0) {
                fn_1_8BC0(player, param->mot[1], 1.0f);
            }
            else {
                fn_1_8BC0(player, param->mot[2], 1.0f);
            }
            player->mode++;
            player->time = 0;
        case 1:
            if (fn_1_1C50(player->no) >= 0 && player->time == 78) {
                fn_1_52AC(0x32D, &player->pos);
            }
            if (++player->time < 120) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    return done;
}

void fn_1_CA88(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    float dist;
    float angle;
    HuVecF pos;
    HuVecF vel;
    work = obj->data;
    player = &work->player;
    dist = 40.0f;
    player->unk1A0 += PSVECMag(&player->vel);
    if (player->unk1A0 > dist) {
        player->unk1A0 -= dist;
        if (player->unk1A0 > dist) {
            player->unk1A0 = dist;
        }
        dist = 120.0 + 20.0 * M774_RANDS();
        angle = (180.0 + player->rot.y) + 30.0 * M774_RANDS();
        pos.x = player->pos.x + dist * HuSin(angle);
        pos.y = 8.0 + player->pos.y;
        pos.z = player->pos.z + dist * HuCos(angle);
        vel.x = 0.0f;
        vel.y = 1.0f;
        vel.z = 0.0f;
        fn_1_EDB0(player->no, &pos, &vel);
    }
}

void fn_1_CCCC(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_9E7C(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_CD34(OMOBJ *obj)
{
    M774_OBJWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (fn_1_1724(3)) {
        player->camBit = 1;
        Hu3DModelCameraSet(mdlId, player->camBit);
    }
    fn_1_9854(player, mdlId);
    pos = player->pos;
    fn_1_1BD8(player->no, &pos);
}

void fn_1_CDDC(HuVecF *pos, float x, s32 flag, HuVecF *out)
{
    float *line;
    s32 num;
    s32 i;
    float z;
    num = 4;
    if (flag) {
        line = lbl_1_data_10C4;
        z = 100.0 + pos->z;
        for (i = 0; i < num; i++, line++) {
            if (z < *line) {
                break;
            }
        }
    }
    else {
        line = &lbl_1_data_10C4[num];
        z = pos->z - 100.0;
        for (i = 0; i < num; i++, line--) {
            if (z > *line) {
                break;
            }
        }
    }
    out->x = (x < 0.0f) ? -250.0 : 250.0;
    out->y = 0.0f;
    out->z = *line;
}

static inline OMOBJ *M774ObjFind(s32 kind, s32 no)
{
    OMOBJ *obj;
    OMOBJ **list;
    M774_OBJWORK *work;
    s32 i;
    for (list = lbl_1_bss_13F0, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->data->kind == kind && work->no == no) {
                return obj;
            }
        }
    }
    return NULL;
}

s32 fn_1_CF10(HuVecF *pos, float range)
{
    s32 result;
    OMOBJ *obj;
    M774_OBJWORK *work;
    M774_BLOCK *block;
    s32 i;
    s32 num;
    float z;
    result = 0;
    obj = M774ObjFind(8, 0);
    if (obj != NULL) {
        work = obj->data;
        block = work->blocks;
        num = M774BlockNum();
        for (i = 0; i < num; i++, block++) {
            if (block->type == 0) {
                continue;
            }
            if (fabs(pos->x - block->pos.x) > 250.0) {
                continue;
            }
            z = block->pos.z + lbl_1_rodata_400[block->type];
            if (fabs(pos->z - z) > range) {
                continue;
            }
            result = 1;
            break;
        }
    }
    return result;
}

s32 fn_1_D0E8(u32 no)
{
    return lbl_1_bss_4E8[no];
}
