#include "REL/m725DLL.h"
#include "REL/m725DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"
#include "game/mg/colman.h"
#include "stdio.h"
double pow(double x, double y); /* nomath.h leaves it out */

/* GXTexCoord2u8 has no FIFO inline in this SDK's GXVert.h. */
static inline void M725_TexCoord2u8(u8 s, u8 t)
{
    GXWGFifo.u8 = s;
    GXWGFifo.u8 = t;
}
void fn_800A7FB0(Quaternion *src, Quaternion *dst); /* PSQUATNormalize */
extern int __float_nan[];
extern int __float_huge[];
/* math.h's inline sqrt (nomath.h keeps math.h out of this REL). */
static inline double M725_Sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0) {
        return 0;
    }
    else if (x) {
        return *(float *)__float_nan;
    }
    return *(float *)__float_huge;
}


/* m725: an engine REL (see lib.c). The game code below is the minigame itself. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M725_VecData(M725_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M725_VecFree(M725_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1BA10(data);
}

static inline void M725_VecInit(M725_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}



#define M725_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M725_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M725_SETSTATE(obj, lbl)      \
    {                                \
        M725_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M725_VDEL(obj, del) ((void *(*)(void *, s16))((M725_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M725_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M725_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M725_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M725_PTMFHANDLER;

typedef struct M725_BOUND_s {
    M725_PTMF ptmf;
    void *obj;
} M725_BOUND;

/* ---- The game (game.c) ---- */
/* MSL's fpclassify for a float: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal. */
static inline int M725_FpClass(float x)
{
    switch ((*(s32 *)&x) & 0x7F800000) {
        case 0x7F800000:
            if ((*(s32 *)&x) & 0x007FFFFF) {
                return 1;
            }
            else {
                return 2;
            }
        case 0:
            if ((*(s32 *)&x) & 0x007FFFFF) {
                return 5;
            }
            else {
                return 3;
            }
    }
    return 4;
}
#define M725_ISNAN(x) (M725_FpClass(x) == 1)
#define M725_ISINF(x) (M725_FpClass(x) == 2)

static inline M725_TREENODE **M725_TreeRootRef(M725_TREENODE **p)
{
    return p;
}
#define M725_TreeRoot(tree) (*M725_TreeRootRef(&(tree)->root))

/* from m779DLL */
typedef struct M725_CAMOBJ_s {
    M725_LISTENER listener; /* 0x00 */
    M725_CAMERA cam; /* 0x10 */
    s32 unk34; /* 0x34 */
    M725_PTMF state; /* 0x38 */
    s32 unk44; /* 0x44 */
    s16 motion; /* 0x48: the opening camera motion's model, -1 when none */
    u8 pad4A[2];
    M725_SHADOW *shadow; /* 0x4C */
    M725_DEBUGCAM debug; /* 0x50 */
} M725_CAMOBJ;

/* from m748DLL */
typedef struct M725_EFFECT_s {
    M725_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08 */
    u8 padA[2];
    s32 unkC; /* 0x0C */
} M725_EFFECT;

/* from m748DLL */
typedef struct M725_FIELD_s {
    M725_LISTENER listener; /* 0x000 */
    M725_MODEL model; /* 0x010: drawn by its hook */
    u8 pad12[2];
    s32 kinds[40]; /* 0x014 */
    HuVecF pos[40]; /* 0x0B4 */
    M725_MODEL items[5]; /* 0x294 */
    u8 pad29E[2];
} M725_FIELD;

/* from m748DLL */
typedef struct M725_FLYER_s {
    M725_LINKNODE node; /* 0x00 */
    M725_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 dead; /* 0x15 */
    u8 pad16[2];
    HuVecF pos; /* 0x18 */
    HuVecF vel; /* 0x24 */
    HuVecF rot; /* 0x30 */
    s32 frame; /* 0x3C */
    M725_MODEL model; /* 0x40 */
    u8 pad42[2];
} M725_FLYER;

/* from m748DLL */
typedef struct M725_GAME_s {
    M725_MGCORE core; /* 0x000 */
    M725_THREAD thread; /* 0x030 */
    M725_GOBJMAN man; /* 0x368 */
    M725_TIMER timer; /* 0x398 */
} M725_GAME;

/* from m756DLL */
typedef struct M725_KURI_s {
    M725_LINKNODE node; /* 0x00 */
    M725_PTMF state; /* 0x08 */
    HuVecF pos; /* 0x14 */
    HuVecF target; /* 0x20 */
    M725_MODEL model; /* 0x2C */
    u8 pad2E[2];
    float rotY; /* 0x30 */
    float speed; /* 0x34 */
    float speedTarget; /* 0x38 */
    s32 timer; /* 0x3C: frames to the next target */
    s32 unk40; /* 0x40 */
    float turn; /* 0x44 */
    float turnTarget; /* 0x48 */
} M725_KURI;

/* from m748DLL */
typedef struct M725_RACER_s {
    M725_LINKNODE node; /* 0x00 */
    M725_PTMF state; /* 0x08 */
    s32 no; /* 0x14: player number */
    s32 charNo; /* 0x18 */
    s32 padNo; /* 0x1C: -1 for a computer player */
    s32 unk20; /* 0x20 */
    s32 dif; /* 0x24: computer difficulty */
    float rotY; /* 0x28 */
    float speed; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    HuVecF knock; /* 0x38: push after a bump */
    float unk44; /* 0x44 */
    u8 jump; /* 0x48 */
    u8 pad49[3];
    HuVecF tilt; /* 0x4C */
    HuVecF pos; /* 0x58 */
    HuVecF oldPos; /* 0x64 */
    HuVecF move; /* 0x70 */
    HuVecF unk7C; /* 0x7C */
    M725_MODEL model; /* 0x88: the ride */
    M725_MODEL chr; /* 0x8A: the character on it */
    u8 winner; /* 0x8C */
    u8 pad8D[3];
    s32 score; /* 0x90 */
    s32 unk94; /* 0x94 */
    s32 unk98; /* 0x98 */
    s32 target; /* 0x9C */
    HuVecF goal; /* 0xA0: where a computer player is heading */
    s32 unkAC; /* 0xAC */
    s32 unkB0; /* 0xB0 */
    M725_VECTOR path; /* 0xB4 */
} M725_RACER;

/* from m783DLL */
typedef struct M725_RUNNER_s M725_RUNNER;

/* from m731DLL */
typedef struct M725_SHOT_s {
    M725_LINKNODE node; /* 0x00 */
    M725_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 done; /* 0x15 */
    u8 pad16[2];
    HuVecF pos; /* 0x18 */
    HuVecF vel; /* 0x24 */
    HuVecF rot; /* 0x30 */
    s32 count; /* 0x3C */
    float scale; /* 0x40 */
    M725_MODEL model; /* 0x44 */
    u8 pad46[2];
} M725_SHOT;

/* from m756DLL */
typedef struct M725_SPRAY_s {
    M725_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08: particle model */
    u8 padA[2];
    HuVecF pos; /* 0x0C */
    HuVecF vel; /* 0x18 */
    s32 unk24; /* 0x24 */
} M725_SPRAY;

/* from m756DLL */
typedef struct M725_SPRITES_s {
    M725_LISTENER listener; /* 0x00 */
    ANIMDATA *anims[3]; /* 0x10 */
} M725_SPRITES;

/* from m735DLL */
typedef struct M725_TEAMSCORE_s {
    M725_LISTENER listener; /* 0x00 */
    M725_EVRECV recv; /* 0x10 */
    M725_SCOREBOX *boxes[2]; /* 0x14 */
    MGSCORE *scores[2]; /* 0x1C */
    M725_PTMF state; /* 0x24 */
} M725_TEAMSCORE;
/* A shot from a player's cannon (fn_1_0; 0x48, on the list lbl_1_bss_C): flies straight
   along its heading until it hits something, leaves the field or lands. */
typedef struct M725_SHOTA_s {
    M725_LINKNODE node; /* 0x00 */
    M725_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 dead; /* 0x15 */
    HuVecF pos; /* 0x18 */
    HuVecF vel; /* 0x24 */
    HuVecF rot; /* 0x30: y is the heading */
    s32 time; /* 0x3C */
    s32 se; /* 0x40 */
    M725_MODEL model; /* 0x44 */
} M725_SHOTA;

/* A shot that knows who fired it (fn_1_8B0; 0x4C, on the list lbl_1_bss_24). */
typedef struct M725_SHOTB_s {
    M725_LINKNODE node; /* 0x00 */
    M725_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 dead; /* 0x15 */
    HuVecF pos; /* 0x18 */
    HuVecF vel; /* 0x24 */
    HuVecF rot; /* 0x30 */
    s32 time; /* 0x3C */
    s32 owner; /* 0x40 */
    s32 se; /* 0x44 */
    M725_MODEL model; /* 0x48 */
} M725_SHOTB;

/* The shots' owner (fn_1_2580; 0x14, lbl_1_bss_44): the two shot models, and the shot lists'
   frame and clean-up. */
typedef struct M725_GUNS_s {
    M725_LISTENER listener; /* 0x00 */
    M725_MODEL shotA; /* 0x10: 0x670014 */
    M725_MODEL shotB; /* 0x12: 0x670015 */
} M725_GUNS;

/* The four field edges, copied as one block. */
typedef struct M725_EDGES_s {
    HuVecF v[4];
} M725_EDGES;

/* The field (fn_1_73A0; 0x50, lbl_1_bss_4C): the stage and four pieces that drop into place
   at the start, one after another, each with a sound as it lands. */
typedef struct M725_STAGE_s {
    M725_LISTENER listener; /* 0x00 */
    M725_MODEL stage; /* 0x10: 0x670000 */
    M725_MODEL pieces[4]; /* 0x12: 0x670001, then 0x670002 three times */
    HuVecF piecePos[4]; /* 0x1C */
    u8 landed[4]; /* 0x4C */
} M725_STAGE;

/* The item spots (fn_1_7B1C; 0x6C, lbl_1_bss_48): seven places on the field where items
   sit, a hook model that draws their markers, and the item model. */
typedef struct M725_SPOTS_s {
    M725_LISTENER listener; /* 0x00 */
    M725_MODEL hook; /* 0x10 */
    u8 pad12[2];
    HuVecF spots[7]; /* 0x14 */
    M725_MODEL item; /* 0x68 */
    u8 pad6A[2];
} M725_SPOTS;

/* The solo player's machine (fn_1_12B4C; 0x11C): its body and four moving parts (two
   pairs, with their motion times and lengths), which fly apart when it is destroyed. */
typedef struct M725_SOLOGEAR_s {
    u8 active; /* 0x00 */
    u8 hidden; /* 0x01 */
    M725_MODEL models[5]; /* 0x02: the body, then the parts */
    float time1; /* 0x0C */
    float time2; /* 0x10 */
    float len1; /* 0x14 */
    float len2; /* 0x18 */
    float time3; /* 0x1C */
    float time4; /* 0x20 */
    float len3; /* 0x24 */
    float len4; /* 0x28 */
    HuVecF pos[5]; /* 0x2C */
    HuVecF rot[5]; /* 0x68 */
    HuVecF vel[5]; /* 0xA4: of the pieces, flying apart */
    HuVecF spin[5]; /* 0xE0 */
} M725_SOLOGEAR;

/* A team player's machine (fn_1_CFF4; 0x164): its body (by player) and six parts, which
   fly apart when it is destroyed. */
typedef struct M725_TEAMGEAR_s {
    u8 active; /* 0x00 */
    u8 hidden; /* 0x01 */
    M725_MODEL models[7]; /* 0x02: the body, then the parts */
    HuVecF pos[7]; /* 0x10 */
    float steer; /* 0x64 */
    HuVecF rot[7]; /* 0x68 */
    HuVecF vel[7]; /* 0xBC: of the pieces, flying apart */
    HuVecF spin[7]; /* 0x110 */
} M725_TEAMGEAR;

/* A player (fn_1_9B04; 0xE0, on the list lbl_1_bss_190): side 0 is the one player alone,
   side 1 the team of three. */
typedef struct M725_PILOT_s {
    M725_LINKNODE node; /* 0x00 */
    u8 unk8; /* 0x08 */
    u8 winner; /* 0x09 */
    u8 padA[2];
    s32 padNo; /* 0x0C: -1 for a computer player */
    float yaw; /* 0x10: degrees */
    float yawTarget; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF chrPos; /* 0x24: the character, on the machine */
    HuVecF unk30; /* 0x30 */
    HuVecF chrRot; /* 0x3C */
    u8 unk48; /* 0x48 */
    u8 seOn; /* 0x49 */
    u8 pad4A[2];
    s32 seNo; /* 0x4C */
    M725_PTMF state; /* 0x50 */
    u8 unk5C; /* 0x5C */
    u8 pad5D[3];
    s32 no; /* 0x60 */
    s32 side; /* 0x64 */
    s32 charNo; /* 0x68 */
    s32 index; /* 0x6C: in the team */
    s32 score; /* 0x70 */
    float speed; /* 0x74: the stick, 0 to 1 */
    s32 motion; /* 0x78 */
    s32 comDif; /* 0x7C */
    M725_MODEL chr; /* 0x80 */
    u8 pad82[2];
    s32 unk84; /* 0x84 */
    u8 dead; /* 0x88 */
    u8 pad89[3];
    s32 blink; /* 0x8C: frames left of the flashing after a hit */
    u8 out; /* 0x90 */
    u8 pad91[3];
    s32 unk94; /* 0x94 */
    float motMax; /* 0x98: the lean motion's length */
    float motTime; /* 0x9C */
    float lean; /* 0xA0: the turn, -5 to 5 */
    s32 comTimer; /* 0xA4 */
    s32 comMode; /* 0xA8 */
    HuVecF comTarget; /* 0xAC */
    s32 vibSmall; /* 0xB8 */
    s32 vibBig; /* 0xBC */
    M725_SOLOGEAR *solo; /* 0xC0 */
    M725_TEAMGEAR *team; /* 0xC4 */
    s32 reload; /* 0xC8: until it can fire again */
    s32 recoil; /* 0xCC: after firing, no steering */
    M725_VECTOR motions; /* 0xD0: s16 */
    M725_ICONROW *lives; /* 0xDC */
} M725_PILOT;

typedef struct M725_VECPAIR_s {
    HuVecF v[2];
} M725_VECPAIR;

/* Where the team machine's six wheels sit, close and spread. */
typedef struct M725_WHEELOFS_s {
    HuVecF v[2][6];
} M725_WHEELOFS;

/* An item on one of the spots (fn_1_14DF8; 0x3C, on the list lbl_1_bss_1BC). */
typedef struct M725_ITEM_s {
    M725_LINKNODE node; /* 0x00 */
    M725_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 dead; /* 0x15 */
    u8 pad16[2];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    s32 frame; /* 0x30 */
    s32 kind; /* 0x34 */
    M725_MODEL model; /* 0x38 */
    u8 pad3A[2];
} M725_ITEM;
extern const s32 lbl_1_rodata_B0[];
extern const float lbl_1_rodata_CC[];
extern const HuVecF lbl_1_rodata_E8[];
extern const HuVecF lbl_1_rodata_11C;
extern const HuVecF lbl_1_rodata_128;
extern const s32 lbl_1_rodata_138[];
extern const s32 lbl_1_rodata_148[];
extern const s32 lbl_1_rodata_1A4[];
extern const s32 lbl_1_rodata_1E8[];
extern const HuVecF lbl_1_rodata_228;
extern const GXColor lbl_1_rodata_234;
extern const HuVecF lbl_1_rodata_244;
extern const GXColor lbl_1_rodata_250;
extern const GXColor lbl_1_rodata_254;
extern const HuVecF lbl_1_rodata_264;
extern const GXColor lbl_1_rodata_270;
extern const HuVecF lbl_1_rodata_2FC;
extern const HuVecF lbl_1_rodata_308;
extern const u32 lbl_1_rodata_360[];
extern const HuVecF lbl_1_rodata_398[];
extern const HuVecF lbl_1_rodata_3C8;
extern const HuVecF lbl_1_rodata_3E8;
extern const M725_VECPAIR lbl_1_rodata_3F4;
extern const float lbl_1_rodata_424[];
extern const float lbl_1_rodata_438[];
extern const HuVecF lbl_1_rodata_440;
extern const float lbl_1_rodata_484[];
extern const HuVecF lbl_1_rodata_498;
extern const u32 lbl_1_rodata_4EC[];
extern const M725_WHEELOFS lbl_1_rodata_508;
extern const float lbl_1_rodata_5C8[];
extern const HuVecF lbl_1_rodata_638[][3];
extern const HuVecF lbl_1_rodata_6C8;
extern const HuVecF lbl_1_rodata_71C;
extern const float lbl_1_rodata_728[];
extern const HuVecF lbl_1_rodata_740;
extern const float lbl_1_rodata_7C8[];
extern M725_PTMF lbl_1_data_0;
extern HuVecF lbl_1_data_C;
extern M725_PTMF lbl_1_data_18;
extern M725_PTMF lbl_1_data_24;
extern HuVecF lbl_1_data_30;
extern M725_PTMF lbl_1_data_3C;
extern void *lbl_1_data_48[];
extern void *lbl_1_data_78[];
extern void *lbl_1_data_8C[];
extern M725_PTMF lbl_1_data_A0;
extern M725_PTMF lbl_1_data_AC;
extern M725_PTMF lbl_1_data_B8;
extern M725_PTMF lbl_1_data_C4;
extern M725_PTMF lbl_1_data_D0;
extern M725_PTMF lbl_1_data_DC;
extern void *lbl_1_data_E8[];
extern char lbl_1_data_FC[];
extern char lbl_1_data_119[];
extern HuVecF lbl_1_data_138;
extern void *lbl_1_data_144[];
extern void *lbl_1_data_158[];
extern void *lbl_1_data_170[];
extern M725_PTMF lbl_1_data_188;
extern M725_PTMF lbl_1_data_194;
extern M725_PTMF lbl_1_data_1A0;
extern M725_PTMF lbl_1_data_1AC;
extern M725_PTMF lbl_1_data_1B8;
extern M725_PTMF lbl_1_data_1C4;
extern char lbl_1_data_1D0[];
extern char lbl_1_data_1EE[];
extern char lbl_1_data_20B[];
extern char lbl_1_data_225[];
extern s32 lbl_1_data_248[][16];
extern char lbl_1_data_348[];
extern M725_PTMF lbl_1_data_358;
extern s32 lbl_1_data_368[][16];
extern M725_PTMF lbl_1_data_468;
extern M725_PTMF lbl_1_data_474;
extern M725_DTORLINK lbl_1_bss_0;
extern M725_LINKNODE lbl_1_bss_C;
extern s8 lbl_1_bss_14;
extern M725_DTORLINK lbl_1_bss_18;
extern M725_LINKNODE lbl_1_bss_24;
extern s8 lbl_1_bss_2C;
extern struct M725_SPRITES_s *lbl_1_bss_30;
extern s32 lbl_1_bss_38;
extern s32 lbl_1_bss_3C;
extern s32 lbl_1_bss_40;
extern struct M725_GUNS_s *lbl_1_bss_44;
extern struct M725_SPOTS_s *lbl_1_bss_48;
extern struct M725_STAGE_s *lbl_1_bss_4C;
extern void *lbl_1_bss_50;
extern s32 lbl_1_bss_60;
extern s32 lbl_1_bss_64;
extern s32 lbl_1_bss_68;
extern M725_FITTARGET lbl_1_bss_70[];
extern M725_DTORLINK lbl_1_bss_B0;
extern M725_LINKNODE lbl_1_bss_BC;
extern float lbl_1_bss_C4;
extern s8 lbl_1_bss_C8;
extern M725_DTORLINK lbl_1_bss_CC;
extern M725_LINKNODE lbl_1_bss_D8;
extern s8 lbl_1_bss_E0;
extern M725_DTORLINK lbl_1_bss_E4;
extern M725_LINKNODE lbl_1_bss_F0;
extern M725_DTORLINK lbl_1_bss_F8;
extern M725_LINKNODE lbl_1_bss_104;
extern M725_DTORLINK lbl_1_bss_10C;
extern M725_LINKNODE lbl_1_bss_118;
extern M725_DTORLINK lbl_1_bss_120;
extern M725_LINKNODE lbl_1_bss_12C;
extern M725_DTORLINK lbl_1_bss_134;
extern M725_LINKNODE lbl_1_bss_140;
extern float lbl_1_bss_148;
extern u8 lbl_1_bss_14C;
extern s32 lbl_1_bss_150;
extern double lbl_1_bss_158;
extern s8 lbl_1_bss_160;
extern double lbl_1_bss_168;
extern s8 lbl_1_bss_170;
extern s32 lbl_1_bss_178;
extern s32 lbl_1_bss_17C;
extern s32 lbl_1_bss_180;
extern M725_DTORLINK lbl_1_bss_184;
extern M725_LINKNODE lbl_1_bss_190;
extern float lbl_1_bss_198;
extern s32 lbl_1_bss_1A0;
extern s32 lbl_1_bss_1A4;
extern s32 lbl_1_bss_1A8;
extern M725_DTORLINK lbl_1_bss_1B0;
extern M725_LINKNODE lbl_1_bss_1BC;
M725_SHOTA *fn_1_0(M725_SHOTA *shot, M725_MODEL *src, HuVecF *pos, float ang);
M725_MODEL *fn_1_12C(M725_MODEL *model, s16 del);
M725_LINKNODE *fn_1_18C(M725_LINKNODE *vec, s16 del);
M725_SHOTA *fn_1_1E4(M725_SHOTA *shot, s16 del);
void fn_1_270(void);
void fn_1_364(void);
void fn_1_394(M725_SHOTA *shot);
void fn_1_434(M725_SHOTA *shot);
void fn_1_474(M725_SHOTA *shot);
void fn_1_668(M725_SHOTA *shot);
void fn_1_6B4(M725_SHOTA *shot);
void fn_1_6C0(void);
u8 fn_1_6C4(HuVecF *pos);
void fn_1_7E4(void);
M725_SHOTB *fn_1_8B0(M725_SHOTB *shot, M725_MODEL *src, HuVecF *pos, float ang, s32 owner);
M725_LINKNODE *fn_1_9E8(M725_LINKNODE *vec, s16 del);
M725_SHOTB *fn_1_A40(M725_SHOTB *shot, s16 del);
void fn_1_ACC(void);
void fn_1_BC0(void);
void fn_1_BF0(M725_SHOTB *shot);
void fn_1_C90(M725_SHOTB *shot);
void fn_1_CD0(M725_SHOTB *shot);
void fn_1_EC8(M725_SHOTB *shot);
void fn_1_F14(M725_SHOTB *shot);
void fn_1_F20(void);
u8 fn_1_F24(HuVecF *pos, float radius);
void fn_1_1050(void);
float fn_1_111C(float sec);
void fn_1_1130(M725_LINKNODE *head, void (*func)(void *));
void fn_1_1190(M725_LINKNODE *head, void (*func)(void *));
void fn_1_11F0(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_1250(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_12B0(void);
M725_LINKNODE *fn_1_1344(M725_LINKNODE *vec, s16 del);
M725_LINKNODE *fn_1_139C(M725_LINKNODE *vec, s16 del);
float fn_1_13F4(float a, float b);
float fn_1_14AC(float a, float b, float max);
double fn_1_1610(HuVecF *a, HuVecF *b);
double fn_1_1640(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
u8 fn_1_1790(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
double fn_1_1980(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
M725_GAME *fn_1_1DE4(M725_GAME *game);
M725_GAME *fn_1_1E58(M725_GAME *game, s16 del);
void fn_1_1EF0(M725_GAME *game);
void fn_1_20B0(M725_GAME *game);
void fn_1_20EC(M725_GAME *game);
void fn_1_2290(M725_GAME *game);
u8 fn_1_2378(M725_GAME *game);
void fn_1_23D4(M725_GAME *game);
s32 fn_1_23F8(s32 sec);
void fn_1_2400(void);
double fn_1_247C(double sec);
void fn_1_2500(void);
M725_GUNS *fn_1_2580(M725_GUNS *guns);
M725_GUNS *fn_1_2658(M725_GUNS *guns, s16 del);
void fn_1_2744(M725_GUNS *guns);
void fn_1_2768(M725_GUNS *guns, HuVecF *pos, float ang);
void fn_1_27C8(M725_GUNS *guns, HuVecF *pos, float ang, s32 owner);
void fn_1_2830(M725_GUNS *guns, s32 ch);
void *fn_1_289C(void *obj, s16 del);
M725_LISTENER *fn_1_28F8(M725_LISTENER *obj, s16 del);
M725_LINKNODE *fn_1_2964(M725_LINKNODE *vec, s16 del);
void fn_1_29BC(void);
M725_CAMOBJ *fn_1_29C0(M725_CAMOBJ *cam);
M725_CAMOBJ *fn_1_2B04(M725_CAMOBJ *cam, s16 del);
void fn_1_2BD0(M725_CAMOBJ *cam);
void fn_1_2C90(M725_CAMOBJ *cam);
M725_VECTOR *fn_1_2E28(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_2EBC(M725_VECTOR *vec, s16 del);
void fn_1_2F48(void);
void fn_1_2F4C(void);
void fn_1_2F50(M725_CAMOBJ *cam);
void fn_1_3048(M725_TEAMSCORE *ts);
void fn_1_308C(M725_CAMOBJ *cam, s32 ch);
void fn_1_31FC(M725_CAMOBJ *cam);
void fn_1_33B0(M725_CAMOBJ *cam);
void fn_1_3424(M725_CAMOBJ *cam);
void *fn_1_345C(void *obj, s16 del);
M725_VECTOR *fn_1_34B8(M725_VECTOR *vec, s16 del);
void fn_1_353C(M725_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_38F4(void);
void fn_1_3930(void);
M725_SPRITES *fn_1_3934(M725_SPRITES *spr);
M725_SPRITES *fn_1_3A18(M725_SPRITES *spr, s16 del);
ANIMDATA *fn_1_3AFC(s32 no);
void fn_1_3B34(M725_SPRITES *spr, s32 ch);
void fn_1_3B4C(M725_SPRITES *spr);
M725_EFFECT *fn_1_3B84(M725_EFFECT *eff, HuVecF *pos);
M725_LINKNODE *fn_1_3C50(M725_LINKNODE *vec, s16 del);
M725_SPRAY *fn_1_3CA8(M725_SPRAY *spray, s16 del);
void fn_1_3D10(void);
void fn_1_3DE0(void);
void fn_1_3E10(M725_EFFECT *eff);
void fn_1_3E94(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M725_EFFECT *fn_1_4160(M725_EFFECT *eff, HuVecF *pos);
M725_LINKNODE *fn_1_4258(M725_LINKNODE *vec, s16 del);
M725_SPRAY *fn_1_42B0(M725_SPRAY *spray, s16 del);
void fn_1_4318(void);
void fn_1_43E8(void);
void fn_1_4418(M725_EFFECT *eff);
void fn_1_449C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M725_EFFECT *fn_1_4770(M725_EFFECT *eff, HuVecF *pos);
M725_LINKNODE *fn_1_4850(M725_LINKNODE *vec, s16 del);
M725_SPRAY *fn_1_48A8(M725_SPRAY *spray, s16 del);
void fn_1_4910(void);
void fn_1_49E0(void);
void fn_1_4A10(M725_EFFECT *eff);
void fn_1_4A94(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M725_EFFECT *fn_1_4DA8(M725_EFFECT *eff, HuVecF *pos);
M725_LINKNODE *fn_1_4F60(M725_LINKNODE *vec, s16 del);
M725_SPRAY *fn_1_4FB8(M725_SPRAY *spray, s16 del);
void fn_1_5020(void);
void fn_1_50F0(void);
void fn_1_5120(M725_EFFECT *eff);
void fn_1_51A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M725_EFFECT *fn_1_548C(M725_EFFECT *eff, HuVecF *pos);
M725_LINKNODE *fn_1_5644(M725_LINKNODE *vec, s16 del);
M725_SPRAY *fn_1_569C(M725_SPRAY *spray, s16 del);
void fn_1_5704(void);
void fn_1_57D4(void);
void fn_1_5804(M725_EFFECT *eff);
void fn_1_5888(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M725_EFFECT *fn_1_5B80(M725_EFFECT *eff, HuVecF *pos);
M725_LINKNODE *fn_1_5C78(M725_LINKNODE *vec, s16 del);
M725_SPRAY *fn_1_5CD0(M725_SPRAY *spray, s16 del);
void fn_1_5D38(void);
void fn_1_5E08(void);
void fn_1_5E38(M725_EFFECT *eff);
void fn_1_5EBC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M725_EFFECT *fn_1_62E0(M725_EFFECT *eff, HuVecF *pos);
M725_LINKNODE *fn_1_63D8(M725_LINKNODE *vec, s16 del);
M725_SPRAY *fn_1_6430(M725_SPRAY *spray, s16 del);
void fn_1_6498(void);
void fn_1_6568(void);
void fn_1_6598(M725_EFFECT *eff);
void fn_1_661C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void *fn_1_6A3C(void *obj, s16 del);
void fn_1_6A98(M725_LINKNODE *head, void (*func)(void *));
void fn_1_6AF8(M725_LINKNODE *head, void (*func)(void *));
void fn_1_6B58(M725_LINKNODE *head, void (*func)(void *));
void fn_1_6BB8(M725_LINKNODE *head, void (*func)(void *));
void fn_1_6C18(M725_LINKNODE *head, void (*func)(void *));
void fn_1_6C78(M725_LINKNODE *head, void (*func)(void *));
void fn_1_6CD8(M725_LINKNODE *head, void (*func)(void *));
void fn_1_6D38(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_6D98(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_6DF8(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_6E58(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_6EB8(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_6F18(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_6F78(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_6FD8(void);
M725_LINKNODE *fn_1_7138(M725_LINKNODE *vec, s16 del);
M725_LINKNODE *fn_1_7190(M725_LINKNODE *vec, s16 del);
M725_LINKNODE *fn_1_71E8(M725_LINKNODE *vec, s16 del);
M725_LINKNODE *fn_1_7240(M725_LINKNODE *vec, s16 del);
M725_LINKNODE *fn_1_7298(M725_LINKNODE *vec, s16 del);
M725_LINKNODE *fn_1_72F0(M725_LINKNODE *vec, s16 del);
M725_LINKNODE *fn_1_7348(M725_LINKNODE *vec, s16 del);
M725_STAGE *fn_1_73A0(M725_STAGE *field);
M725_STAGE *fn_1_76D0(M725_STAGE *field, s16 del);
void fn_1_7820(M725_STAGE *field);
void fn_1_799C(M725_STAGE *crowd, s32 ch);
void *fn_1_79C4(void *obj, s16 del);
void fn_1_7A20(void);
void fn_1_7A6C(HuVecF *out);
M725_SPOTS *fn_1_7B1C(M725_SPOTS *spots);
M725_SPOTS *fn_1_7CEC(M725_SPOTS *spots, s16 del);
void fn_1_7DD4(HuVecF *pos);
void fn_1_82A0(M725_SPOTS *spots, HuVecF *a, HuVecF *b, HuVecF *outA, HuVecF *outB);
void fn_1_8724(M725_SPOTS *spots);
void fn_1_9730(M725_SPOTS *spots);
void fn_1_9750(M725_SPOTS *spots, s32 ch);
void fn_1_97B8(void);
void fn_1_97BC(void);
void *fn_1_97C0(void *obj, s16 del);
M725_LINKNODE *fn_1_981C(void);
M725_LINKNODE *fn_1_9840(void);
void fn_1_984C(void);
void fn_1_98F0(HuVecF *pos, s32 side, s32 index);
void fn_1_9A28(M725_PILOT *player);
void fn_1_9AC0(M725_PILOT *player);
M725_PILOT *fn_1_9B04(M725_PILOT *player, s32 no, s32 side, s32 index);
M725_PILOT *fn_1_A02C(M725_PILOT *player, s16 del);
s16 fn_1_A320(M725_PILOT *player, u32 dataNum);
void fn_1_A39C(void);
void fn_1_A448(void);
u8 fn_1_A56C(void);
void fn_1_A608(void);
void fn_1_A66C(M725_PILOT *player);
void fn_1_A734(HuVecF *pos);
u8 fn_1_A7C4(void);
void fn_1_A84C(void);
void fn_1_A850(M725_PILOT *player);
void fn_1_A894(M725_PILOT *player);
void fn_1_A8D8(M725_PILOT *player);
void fn_1_A930(M725_PILOT *player);
void fn_1_A988(M725_PILOT *player);
void fn_1_A9E0(M725_PILOT *player);
void fn_1_AA08(M725_PILOT *player);
void fn_1_AA50(M725_PILOT *player);
void fn_1_ABB4(M725_PILOT *player);
void fn_1_ADC8(M725_PILOT *player);
void fn_1_AE80(M725_PILOT *player, s32 motion, u8 once);
void fn_1_AF34(M725_PILOT *player, s32 motion, s32 unused);
void fn_1_AFBC(M725_PILOT *player);
void fn_1_B1A4(M725_PILOT *player);
void fn_1_B34C(M725_PILOT *player);
void fn_1_B468(M725_PILOT *player);
M725_LISTENER **fn_1_B498(M725_LISTENER **ptr, s16 del);
M725_VECTOR *fn_1_B514(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_B5A8(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_B634(M725_VECTOR *vec, s16 del);
M725_LINKNODE *fn_1_B6B8(M725_LINKNODE *vec, s16 del);
s16 *fn_1_B710(M725_VECTOR *vec, u32 i);
void fn_1_B788(M725_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_BB38(M725_VECTOR *vec, u32 num);
void fn_1_BC60(void);
M725_LINKNODE *fn_1_BD04(M725_LINKNODE *vec, s16 del);
void fn_1_BD5C(M725_LINKNODE *head, void (*func)(void *));
void fn_1_BDBC(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_BE1C(M725_PILOT *player);
void fn_1_BE54(M725_PILOT *player);
u8 fn_1_C004(M725_PILOT *self, HuVecF *pos);
u8 fn_1_C0A4(M725_PILOT *player, HuVecF *dir);
void fn_1_CC0C(M725_PILOT *player);
void fn_1_CC10(M725_PILOT *player);
void fn_1_CC14(M725_PILOT *player);
void fn_1_CC18(M725_PILOT *player);
void fn_1_CD38(M725_PILOT *player, HuVecF *dir);
M725_TEAMGEAR *fn_1_CFF4(M725_TEAMGEAR *gear, s32 no);
void fn_1_D444(float *ang, float turns);
void fn_1_D4C4(M725_TEAMGEAR *gear, float left, float right, float steer);
void fn_1_D908(M725_TEAMGEAR *gear);
void fn_1_D98C(M725_TEAMGEAR *gear);
void fn_1_DA48(M725_TEAMGEAR *gear);
void fn_1_DAB4(M725_TEAMGEAR *gear, HuVecF *pos, float yaw);
void fn_1_DF44(HuVecF *piece, HuVecF *mid, HuVecF *vel, HuVecF *spin);
void fn_1_E198(M725_TEAMGEAR *gear);
void fn_1_F0C8(HuVecF *ang, HuVecF *spin);
void fn_1_F224(M725_TEAMGEAR *gear);
void fn_1_FBB8(M725_TEAMGEAR *gear, s32 blink);
u8 fn_1_FD54(M725_PILOT *player, HuVecF *dir);
u8 fn_1_FEA0(M725_PILOT *player, HuVecF *pos);
u8 fn_1_FFE0(M725_PILOT *player, HuVecF *pos);
void fn_1_10120(M725_PILOT *player);
u8 fn_1_102A8(M725_PILOT *player, s32 side);
u8 fn_1_104B8(M725_PILOT *player, HuVecF *dir);
BOOL fn_1_10634(M725_PILOT *player, HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB, float dist);
void fn_1_109D4(M725_PILOT *player);
u8 fn_1_10F80(HuVecF *pos, s32 owner);
u8 fn_1_113C0(HuVecF *pos);
void fn_1_117D0(void);
void fn_1_11820(M725_PILOT *player);
void fn_1_1182C(M725_PILOT *player);
u8 fn_1_119C4(M725_PILOT *player, HuVecF *pos);
u8 fn_1_11B6C(M725_PILOT *player, HuVecF *dir);
void fn_1_12748(M725_PILOT *player);
void fn_1_1274C(M725_PILOT *player);
void fn_1_12750(M725_PILOT *player);
void fn_1_12754(M725_PILOT *player);
void fn_1_12858(M725_PILOT *player, HuVecF *dir);
M725_SOLOGEAR *fn_1_12B4C(M725_SOLOGEAR *gear);
float fn_1_12ED0(float time, float add);
void fn_1_12F20(M725_SOLOGEAR *gear, float left, float right);
void fn_1_1310C(M725_SOLOGEAR *gear);
void fn_1_13178(M725_SOLOGEAR *gear);
void fn_1_1320C(M725_SOLOGEAR *gear);
void fn_1_13278(M725_SOLOGEAR *gear, HuVecF *pos, float yaw);
void fn_1_135D0(HuVecF *piece, HuVecF *mid, HuVecF *vel, HuVecF *spin);
void fn_1_13824(M725_SOLOGEAR *gear);
void fn_1_142F0(HuVecF *ang, HuVecF *spin);
void fn_1_1444C(M725_SOLOGEAR *gear);
void fn_1_14BFC(M725_SOLOGEAR *gear, s32 blink);
M725_ITEM *fn_1_14DF8(M725_ITEM *item, M725_MODEL *src, HuVecF *pos, s32 kind);
M725_LINKNODE *fn_1_14F30(M725_LINKNODE *vec, s16 del);
void fn_1_14F88(void);
void fn_1_15074(void);
void fn_1_150A4(M725_ITEM *item);
void fn_1_150E4(M725_ITEM *item);
void fn_1_15124(void);
void fn_1_15128(M725_ITEM *item);
void fn_1_151C4(M725_ITEM *item);
void fn_1_15248(void);
void fn_1_1524C(void);
void fn_1_15328(HuVecF *pos, HuVecF *center, HuVecF *ofs);
void fn_1_15630(HuVecF *pos, HuVecF *a, HuVecF *b, HuVecF *center);
void fn_1_15964(HuVecF *pos, HuVecF *center, HuVecF *corner);
void fn_1_163B4(HuVecF *pos, HuVecF *corner);
void fn_1_16884(HuVecF *pos, HuVecF *center, HuVecF *ofs, float radius);
void fn_1_16B88(HuVecF *pos, HuVecF *ofs, float radius);
u8 fn_1_17030(HuVecF *pos, u8 take);
void fn_1_172FC(M725_LINKNODE *head, void (*func)(void *));
void fn_1_1735C(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *));
void fn_1_173BC(void);
M725_LINKNODE *fn_1_17414(M725_LINKNODE *vec, s16 del);

#define M725_RAD2ANG 10430.378350470453
#define M725_ANG2RAD 0.00009587379924285257

/* from m781DLL */
static inline float M725_AngToRad(s32 ang)
{
    return M725_ANG2RAD * ang;
}

/* from m781DLL */
static inline s32 M725_AngWrap(s32 ang)
{
    return (s32)(u16)(ang - 0x8000) - 0x8000;
}

/* from m779DLL */
static inline double M725_Dot(HuVecF *a, HuVecF *b)
{
    return (double)a->z * b->z + ((double)a->x * b->x + (double)a->y * b->y);
}

/* from m748DLL */
static inline void M725_EffectDelete(M725_EFFECT *eff)
{
    Hu3DModelKill(eff->model);
    if (eff) {
        fn_1_26C5C(&eff->node, 0);
    }
    fn_1_1BA10(eff);
}

/* from m779DLL */
static inline u8 M725_InUnit(double t)
{
    u8 in = 0;
    if (t >= 0.0 && t <= 1.0) {
        in = 1;
    }
    return in;
}

/* from m748DLL */
static inline void M725_ItemDelete(M725_ITEM *item)
{
    if (&item->model && &item->model) {
        fn_1_28A00(&item->model, -1);
    }
    if (item) {
        fn_1_26C5C(&item->node, 0);
    }
    fn_1_1BA10(item);
}

/* from m748DLL */
static inline M725_ITEM *M725_ItemFirst(void)
{
    M725_LINKNODE *node = lbl_1_bss_1BC.prev;
    M725_LINKNODE *n = node;
    return (M725_ITEM *)n;
}

/* from m748DLL */
static inline void M725_ItemTake(M725_ITEM *item)
{
    item->alive = 0;
    fn_1_28A80(&item->model, 0x40000002);
    fn_1_28A80(&item->model, 0x40000001);
    fn_1_298FC(&item->model, 0.0f);
    M725_SETSTATE(item, lbl_1_data_474);
}

/* from m779DLL */
static inline void M725_ListenerInit4(M725_LISTENER *l)
{
    fn_1_26C50(&l->node);
    l->vtbl = lbl_1_data_8C;
    l->eventId = 0;
}

/* from m779DLL */
static inline double M725_Project(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    HuVecF d;
    double len2;
    double t;

    PSVECSubtract(b, a, &d);
    len2 = M725_Dot(&d, &d);
    t = (M725_Dot(pt, &d) - M725_Dot(a, &d)) / len2;
    PSVECScale(&d, &d, t);
    PSVECAdd(a, &d, out);
    return t;
}

/* from m779DLL */
static inline u8 M725_OnSegment(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    return M725_InUnit(M725_Project(a, b, pt, out));
}


/* from m781DLL */
static inline s32 M725_RadToAng(float rad)
{
    return (s32)(M725_RAD2ANG * rad);
}

/* from m756DLL */
static inline void M725_SprayDelete(M725_SPRAY *spray)
{
    Hu3DModelKill(spray->model);
    if (spray) {
        fn_1_26C5C(&spray->node, 0);
    }
}


/* The body of a shot's delete (fn_1_1E4 and fn_1_A40), shared by the clean-ups. */
#define M725_SHOTFREE(shot)                          \
    {                                                \
        fn_1_17894((shot)->se);                      \
        if (&(shot)->model && &(shot)->model) {      \
            fn_1_28A00(&(shot)->model, -1);          \
        }                                            \
        if ((shot)) {                                \
            fn_1_26C5C(&(shot)->node, 0);            \
        }                                            \
    }

/* Keeps pos off the two blocks on the field (a 400 square round (-625, 0, 0) and a 350 by
   1000 strip at (625, 0, 0)) and inside the ring 1100 from the middle. */
static inline void M725_SpotClamp(HuVecF *pos)
{
    HuVecF a = lbl_1_rodata_2FC;
    HuVecF b;
    float x;
    float z;
    float dist;

    if (pos->x > a.x - 400.0f && pos->x < a.x + 400.0f && pos->z > a.z - 400.0f && pos->z < a.z + 400.0f) {
        if (pos->x > a.x) {
            pos->x = a.x + 400.0f;
        }
        if (pos->x < a.x) {
            pos->x = a.x - 400.0f;
        }
        if (pos->z > a.z) {
            pos->z = a.z + 400.0f;
        }
        if (pos->z < a.z) {
            pos->z = a.z - 400.0f;
        }
    }
    b = lbl_1_rodata_308;
    if (pos->x > b.x - 350.0f && pos->x < b.x + 350.0f && pos->z > b.z - 1000.0f && pos->z < b.z + 1000.0f) {
        pos->x = b.x - 350.0f;
        if (pos->z > b.z) {
            pos->z = b.z + 1000.0f;
        }
        if (pos->z < b.z) {
            pos->z = b.z - 1000.0f;
        }
    }
    x = pos->x;
    z = pos->z;
    dist = M725_Sqrt(x * x + z * z);
    if (!lbl_1_bss_160) {
        lbl_1_bss_158 = 1100.0;
        lbl_1_bss_160 = 1;
    }
    if (dist > lbl_1_bss_158) {
        pos->x = lbl_1_bss_158 * (x / dist);
        pos->z = lbl_1_bss_158 * (z / dist);
    }
}

/* Pushes two spots apart: if a and b are closer than 500 (on the ground), outA and outB get
   half the gap each way; if they sit on top of each other, a random direction. */
static inline void M725_SpotPush(M725_SPOTS *spots, HuVecF *a, HuVecF *b, HuVecF *outA, HuVecF *outB)
{
    float dx;
    float dz;
    float dist;
    float k;
    float angle;
    float c;
    float s;

    if (!lbl_1_bss_170) {
        lbl_1_bss_168 = 500.0;
        lbl_1_bss_170 = 1;
    }
    dx = b->x - a->x;
    dz = b->z - a->z;
    dist = M725_Sqrt(dx * dx + dz * dz);
    if (dist > lbl_1_bss_168) {
        outA->x = 0.0f;
        outA->y = 0.0f;
        outA->z = 0.0f;
        outB->x = 0.0f;
        outB->y = 0.0f;
        outB->z = 0.0f;
    }
    else if (dist < 1.0) {
        angle = 360.0f * fn_1_2B1F0() - 180.0f;
        c = lbl_1_bss_168 * cos(3.141592653589793 * angle / 180.0);
        s = lbl_1_bss_168 * sin(3.141592653589793 * angle / 180.0);
        outA->x = c;
        outA->z = s;
        outB->x = -c;
        outB->z = -s;
    }
    else {
        k = 0.5 * lbl_1_bss_168 / dist;
        outA->x = k * (a->x - b->x);
        outA->z = k * (a->z - b->z);
        outB->x = k * (b->x - a->x);
        outB->z = k * (b->z - a->z);
    }
}

/* Where a player starts: the one alone at the left, the team spread along the right. */
static inline void M725_StartPos(HuVecF *pos, s32 side, s32 index)
{
    if (side == 0) {
        pos->x = -625.0f;
        pos->y = -lbl_1_bss_198 * fn_1_247C(2.5);
        pos->z = 0.0f;
    }
    else {
        pos->x = 640.0f;
        pos->y = -lbl_1_bss_198 * fn_1_247C(2.0 - 0.5 * index);
        pos->z = index * 632 - 632;
    }
}

/* Stops the player's looping sound. */
static inline void M725_PlayerSeStop(M725_PILOT *player)
{
    if (player->seOn) {
        player->seOn = FALSE;
        fn_1_17894(player->seNo);
    }
}

/* A team computer picks its next plan (by its level): 0 to 2 drive to a random place, 3 goes
   after the one player; and how long until it picks again. */
static inline void M725_TeamPlan(M725_PILOT *player)
{
    HuVecF dir;
    Mtx rot;
    float t;
    s32 unused;

    unused = fn_1_2B16C();
    player->comMode = lbl_1_data_248[player->comDif][fn_1_2B16C() & 0xF];
    if (player->comMode != 3) {
        dir = lbl_1_rodata_440;
        dir.z = 500.0f + 100.0f * (7.0f * fn_1_2B1F0());
        PSMTXRotRad(rot, 'y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
        PSMTXMultVec(rot, &dir, &player->comTarget);
    }
    if (player->comMode != 3) {
        t = fn_1_111C(1.0f);
        t = fn_1_2B1F0() * t;
        player->comTimer = fn_1_247C(0.5) + t;
    }
    else {
        t = fn_1_111C(0.5f);
        t = fn_1_2B1F0() * t;
        player->comTimer = fn_1_247C(0.2) + t;
    }
}

/* Turns an angle by a number of turns, kept within -180 to 180. */
static inline void M725_Spin(float *ang, float turns)
{
    *ang += turns * 360.0f;
    if (*ang > 180.0f) {
        *ang -= 360.0f;
    }
    if (*ang < -180.0f) {
        *ang += 360.0f;
    }
}

/* A piece of a destroyed machine flies off: away from the middle, up, and spinning. */
static inline void M725_PieceFly(HuVecF *piece, HuVecF *mid, HuVecF *vel, HuVecF *spin)
{
    PSVECSubtract(piece, mid, vel);
    PSVECScale(vel, vel, 3.0f);
    vel->x += 100.0f * (3.0f * fn_1_2B1F0()) - 300.0f;
    vel->z += 100.0f * (3.0f * fn_1_2B1F0()) - 300.0f;
    vel->y = 100.0f * (3.0f * fn_1_2B1F0()) - 300.0f;
    spin->x = 500.0 * fn_1_2B1F0() - 250.0;
    spin->y = 500.0 * fn_1_2B1F0() - 250.0;
    spin->z = 500.0 * fn_1_2B1F0() - 250.0;
    PSVECScale(vel, vel, 1.0 / fn_1_111C(1.0f));
    PSVECScale(spin, spin, 1.0 / fn_1_111C(1.0f));
    vel->y += 4000.0f / fn_1_111C(1.5f);
}

/* Adds a spin to an angle, each part kept within -180 to 180. */
static inline void M725_AngAdd(HuVecF *ang, HuVecF *spin)
{
    PSVECAdd(ang, spin, ang);
    if (ang->x > 180.0f) {
        ang->x -= 360.0f;
    }
    if (ang->y > 180.0f) {
        ang->y -= 360.0f;
    }
    if (ang->z > 180.0f) {
        ang->z -= 360.0f;
    }
    if (ang->x < -180.0f) {
        ang->x += 360.0f;
    }
    if (ang->y < -180.0f) {
        ang->y += 360.0f;
    }
    if (ang->z < -180.0f) {
        ang->z += 360.0f;
    }
}

/* A player is hit: one life less, a short flashing, and out at none. */
static inline void M725_PilotHit(M725_PILOT *player)
{
    player->blink = fn_1_247C(0.5);
    player->score--;
    fn_1_2EDEC(player->lives);
    if (player->score <= 0) {
        player->score = 0;
        player->dead = TRUE;
        player->blink = 0;
        player->out = TRUE;
        fn_1_9AC0(player);
        if (player->side == 0) {
            fn_1_18AF8(1, 0x5B6, &player->pos);
            fn_1_13824(player->solo);
        }
        else {
            fn_1_18AF8(1, 0x5BA, &player->pos);
            fn_1_E198(player->team);
        }
        M725_SETSTATE(player, lbl_1_data_358);
        player->vibBig = fn_1_247C(0.25);
    }
    else {
        if (player->side == 0) {
            fn_1_18AF8(1, 0x5B4, &player->pos);
        }
        else {
            fn_1_18AF8(1, 0x5B8, &player->pos);
        }
        player->vibSmall = fn_1_247C(0.25);
    }
}

/* Pushes two players apart so that they end up dist apart; TRUE when they were closer. */
static inline BOOL M725_PilotPush(HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB, float dist)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    float len = M725_Sqrt(dx * dx + dz * dz);
    float midX;
    float midZ;
    float ox;
    float oz;

    if (!(len < dist) || 0.0 == len) {
        pushA->x = 0.0f;
        pushA->y = 0.0f;
        pushA->z = 0.0f;
        pushB->x = 0.0f;
        pushB->y = 0.0f;
        pushB->z = 0.0f;
        return FALSE;
    }
    midX = (b->x + a->x) * 0.5;
    midZ = (b->z + a->z) * 0.5;
    ox = dx * dist / len;
    oz = dz * dist / len;
    ox *= 0.5;
    oz *= 0.5;
    pushA->x = midX - ox - a->x;
    pushA->z = midZ - oz - a->z;
    pushB->x = midX + ox - b->x;
    pushB->z = midZ + oz - b->z;
    return TRUE;
}

/* The one computer player picks its next plan (by its level): 0 and 1 drive to a random
   place, 2 to 4 go after the team; and how long until it picks again. */
static inline void M725_SoloPlan(M725_PILOT *player)
{
    HuVecF dir;
    Mtx rot;
    float t;

    player->comMode = lbl_1_data_368[player->comDif][fn_1_2B16C() & 0xF];
    if (player->comMode < 2) {
        dir = lbl_1_rodata_6C8;
        dir.z = 100.0f * (13.0f * fn_1_2B1F0());
        PSMTXRotRad(rot, 'y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
        PSMTXMultVec(rot, &dir, &player->comTarget);
    }
    if (player->comMode < 2) {
        t = fn_1_111C(0.5f);
        t = fn_1_2B1F0() * t;
        player->comTimer = fn_1_247C(0.2) + t;
    }
    else {
        t = fn_1_111C(2.0f);
        t = fn_1_2B1F0() * t;
        player->comTimer = fn_1_247C(1.0) + t;
    }
}

/* Adds to a motion time that runs 0 to 1, wrapping round. */
static inline float M725_TimeAdd(float time, float add)
{
    float t = time + add;
    if (t > 1.0f) {
        t -= 1.0f;
    }
    if (t < 0.0f) {
        t += 1.0f;
    }
    return t;
}

/* Copies a vector part by part and returns where it went. */
static inline HuVecF *M725_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    return dst;
}

/* Keeps the wall from pos + a to pos + b 60 away from center, moving pos. */
static inline void M725_WallPush(HuVecF *pos, HuVecF *a, HuVecF *b, HuVecF *center)
{
    HuVecF pa;
    HuVecF pb;
    HuVecF near;
    float d;
    float dx;
    float dz;
    float dist;
    float nx;
    float nz;

    PSVECAdd(pos, a, &pa);
    PSVECAdd(pos, b, &pb);
    d = fn_1_1980(&pa, &pb, center, &near);
    if (d >= 0.0 && d <= 60.0) {
        dx = near.x - center->x;
        dz = near.z - center->z;
        dist = M725_Sqrt(dx * dx + dz * dz);
        nx = center->x + 60.0 * dx / dist;
        nz = center->z + 60.0 * dz / dist;
        pos->x += nx - near.x;
        pos->z += nz - near.z;
    }
}

/* Keeps four points round pos (pos + ofs[i]) 60 away from a post at center, moving pos. */
static inline void M725_PostPush4(HuVecF *pos, HuVecF *center, HuVecF *ofs)
{
    s32 i;
    float px;
    float pz;
    float dx;
    float dz;
    float dist;
    float nx;
    float nz;

    for (i = 0; i < 4; i++) {
        px = pos->x + ofs[i].x;
        pz = pos->z + ofs[i].z;
        dx = px - center->x;
        dz = pz - center->z;
        dist = M725_Sqrt(dx * dx + dz * dz);
        if (dist < 60.0 && dist > 0.0) {
            nx = center->x + 60.0 * dx / dist;
            nz = center->z + 60.0 * dz / dist;
            pos->x += nx - px;
            pos->z += nz - pz;
        }
    }
}

/* Keeps three points round pos (pos + ofs[i]) radius + 60 away from center, moving pos. */
static inline void M725_PostPush3(HuVecF *pos, HuVecF *center, HuVecF *ofs, float radius)
{
    float limit = 60.0 + radius;
    s32 i;
    float px;
    float pz;
    float dx;
    float dz;
    float dist;
    float nx;
    float nz;

    for (i = 0; i < 3; i++) {
        px = pos->x + ofs[i].x;
        pz = pos->z + ofs[i].z;
        dx = px - center->x;
        dz = pz - center->z;
        dist = M725_Sqrt(dx * dx + dz * dz);
        if (dist < limit && dist > 0.0) {
            nx = center->x + limit * dx / dist;
            nz = center->z + limit * dz / dist;
            pos->x += nx - px;
            pos->z += nz - pz;
        }
    }
}

/* TRUE when a list has nothing on it. */
static inline u8 M725_ListEmpty(M725_LINKNODE *head)
{
    u8 empty = FALSE;
    if (head->prev == head && head->prev == head->next) {
        empty = TRUE;
    }
    return empty;
}

/* A shot at pos flying along heading ang, using a copy of model src. */
M725_SHOTA *fn_1_0(M725_SHOTA *shot, M725_MODEL *src, HuVecF *pos, float ang)
{
    M725_LINKNODE *node = &shot->node;

    fn_1_26C50(node);
    shot->alive = 1;
    shot->dead = 0;
    shot->pos = *pos;
    fn_1_2889C(&shot->model, src);
    fn_1_26D14(&shot->node, &lbl_1_bss_C);
    fn_1_28DDC(&shot->model, 2);
    fn_1_28A48(&shot->model, 0x4000);
    fn_1_28A80(&shot->model, 1);
    shot->rot.z = 0.0f;
    shot->rot.x = 0.0f;
    shot->rot.y = ang;
    fn_1_434(shot);
    M725_SETSTATE(shot, lbl_1_data_0);
    shot->se = fn_1_18AF8(1, 0x5B5, pos);
    return shot;
}

/* Deletes a heap model handle. */
M725_MODEL *fn_1_12C(M725_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_28A00(model, -1);
        }
        if (del > 0) {
            fn_1_1BA10(model);
        }
    }
    return model;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_18C(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* Deletes a shot. */
M725_SHOTA *fn_1_1E4(M725_SHOTA *shot, s16 del)
{
    if (shot) {
        M725_SHOTFREE(shot);
        if (del > 0) {
            fn_1_1BA10(shot);
        }
    }
    return shot;
}

/* Deletes every shot. */
void fn_1_270(void)
{
    u8 empty;
    M725_SHOTA *shot;

    for (;;) {
        empty = FALSE;
        if (lbl_1_bss_C.prev == &lbl_1_bss_C && lbl_1_bss_C.prev == lbl_1_bss_C.next) {
            empty = TRUE;
        }
        if (empty) {
            break;
        }
        shot = (M725_SHOTA *)lbl_1_bss_C.next;
        if (shot) {
            M725_SHOTFREE(shot);
            fn_1_1BA10(shot);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_364(void)
{
    fn_1_1190(&lbl_1_bss_C, (void (*)(void *))fn_1_394);
}

/* A shot's frame: run its state, then show it, or delete it once it is done. */
void fn_1_394(M725_SHOTA *shot)
{
    M725_CALLPTMF1(shot->state, shot);
    if (!shot->dead) {
        fn_1_434(shot);
    }
    else if (shot) {
        M725_SHOTFREE(shot);
        fn_1_1BA10(shot);
    }
}

/* Puts the shot's model where the shot is. */
void fn_1_434(M725_SHOTA *shot)
{
    fn_1_28BF8(&shot->model, &shot->rot);
    fn_1_28B68(&shot->model, &shot->pos);
}

/* Flying: move along the heading, leave a trail, and burst on a hit, past the field's edge
   (1500 from the middle) or on the ground. */
void fn_1_474(M725_SHOTA *shot)
{
    Mtx rot;
    void *trail;
    u8 hit;
    void *burst;

    if (!lbl_1_bss_14) {
        lbl_1_data_C.z = 3000.0f / fn_1_111C(1.0f);
        lbl_1_bss_14 = 1;
    }
    shot->time++;
    PSMTXRotRad(rot, 'y', 0.017453292f * shot->rot.y);
    PSMTXMultVec(rot, &lbl_1_data_C, &shot->vel);
    shot->pos.x += shot->vel.x;
    shot->pos.z += shot->vel.z;
    fn_1_28BF8(&shot->model, &shot->rot);
    fn_1_28B68(&shot->model, &shot->pos);
    fn_1_192F0(1, shot->se, &shot->pos);
    fn_1_19880(1, shot->se, &shot->pos);
    trail = fn_1_1B910(0x10);
    if (trail) {
        trail = fn_1_548C(trail, &shot->pos);
    }
    hit = fn_1_113C0(&shot->pos);
    if (shot->pos.x * shot->pos.x + shot->pos.z * shot->pos.z > 2250000.0f) {
        hit = TRUE;
    }
    if (fn_1_17030(&shot->pos, 1)) {
        hit = TRUE;
    }
    if (hit) {
        fn_1_18AF8(1, 0x5BB, &shot->pos);
        burst = fn_1_1B910(0x10);
        if (burst) {
            burst = fn_1_3B84(burst, &shot->pos);
        }
        shot->dead = TRUE;
    }
}

/* Stops the shot: it goes away next frame. */
void fn_1_668(M725_SHOTA *shot)
{
    shot->alive = 0;
    M725_SETSTATE(shot, lbl_1_data_18);
}

/* Stopped. */
void fn_1_6B4(M725_SHOTA *shot)
{
    shot->dead = TRUE;
}

void fn_1_6C0(void)
{
}

/* Stops every shot within 60 of pos, with a burst; returns whether any was hit. */
u8 fn_1_6C4(HuVecF *pos)
{
    M725_SHOTA *it = (M725_SHOTA *)lbl_1_bss_C.prev;
    M725_LINKNODE *end = &lbl_1_bss_C;
    u8 hit;
    HuVecF d;
    float dist;
    void *burst;

    for (hit = FALSE; (M725_LINKNODE *)it != end; it = (M725_SHOTA *)it->node.prev) {
        if (it->alive) {
            PSVECSubtract(pos, &it->pos, &d);
            dist = PSVECMag(&d);
            if (dist < 60.0) {
                it->alive = 0;
                M725_SETSTATE(it, lbl_1_data_18);
                hit = TRUE;
                burst = fn_1_1B910(0x10);
                if (burst) {
                    burst = fn_1_3B84(burst, &it->pos);
                }
            }
        }
    }
    return hit;
}

/* Stops every shot, with a burst. */
void fn_1_7E4(void)
{
    M725_SHOTA *it = (M725_SHOTA *)lbl_1_bss_C.prev;
    M725_LINKNODE *end;
    void *burst;

    for (end = &lbl_1_bss_C; (M725_LINKNODE *)it != end; it = (M725_SHOTA *)it->node.prev) {
        if (it->alive) {
            it->alive = 0;
            M725_SETSTATE(it, lbl_1_data_18);
            burst = fn_1_1B910(0x10);
            if (burst) {
                burst = fn_1_3B84(burst, &it->pos);
            }
        }
    }
}

/* A shot fired by player owner at pos along heading ang, using a copy of model src. */
M725_SHOTB *fn_1_8B0(M725_SHOTB *shot, M725_MODEL *src, HuVecF *pos, float ang, s32 owner)
{
    M725_LINKNODE *node = &shot->node;

    fn_1_26C50(node);
    shot->alive = 1;
    shot->dead = 0;
    shot->pos = *pos;
    shot->owner = owner;
    fn_1_2889C(&shot->model, src);
    fn_1_26D14(&shot->node, &lbl_1_bss_24);
    fn_1_28DDC(&shot->model, 2);
    fn_1_28A48(&shot->model, 0x4000);
    fn_1_28A80(&shot->model, 1);
    shot->rot.z = 0.0f;
    shot->rot.x = 0.0f;
    shot->rot.y = ang;
    fn_1_C90(shot);
    M725_SETSTATE(shot, lbl_1_data_24);
    shot->se = fn_1_18AF8(1, 0x5B9, pos);
    return shot;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_9E8(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* Deletes a shot. */
M725_SHOTB *fn_1_A40(M725_SHOTB *shot, s16 del)
{
    if (shot) {
        M725_SHOTFREE(shot);
        if (del > 0) {
            fn_1_1BA10(shot);
        }
    }
    return shot;
}

/* Deletes every shot. */
void fn_1_ACC(void)
{
    u8 empty;
    M725_SHOTB *shot;

    for (;;) {
        empty = FALSE;
        if (lbl_1_bss_24.prev == &lbl_1_bss_24 && lbl_1_bss_24.prev == lbl_1_bss_24.next) {
            empty = TRUE;
        }
        if (empty) {
            break;
        }
        shot = (M725_SHOTB *)lbl_1_bss_24.next;
        if (shot) {
            M725_SHOTFREE(shot);
            fn_1_1BA10(shot);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_BC0(void)
{
    fn_1_1130(&lbl_1_bss_24, (void (*)(void *))fn_1_BF0);
}

/* A shot's frame: run its state, then show it, or delete it once it is done. */
void fn_1_BF0(M725_SHOTB *shot)
{
    M725_CALLPTMF1(shot->state, shot);
    if (!shot->dead) {
        fn_1_C90(shot);
    }
    else if (shot) {
        M725_SHOTFREE(shot);
        fn_1_1BA10(shot);
    }
}

/* Puts the shot's model where the shot is. */
void fn_1_C90(M725_SHOTB *shot)
{
    fn_1_28BF8(&shot->model, &shot->rot);
    fn_1_28B68(&shot->model, &shot->pos);
}

/* Flying: move along the heading, leave a trail, and burst on a hit (never its owner),
   past the field's edge or on the ground. */
void fn_1_CD0(M725_SHOTB *shot)
{
    Mtx rot;
    void *trail;
    u8 hit;
    void *burst;

    if (!lbl_1_bss_2C) {
        lbl_1_data_30.z = 3000.0f / fn_1_111C(1.0f);
        lbl_1_bss_2C = 1;
    }
    shot->time++;
    PSMTXRotRad(rot, 'y', 0.017453292f * shot->rot.y);
    PSMTXMultVec(rot, &lbl_1_data_30, &shot->vel);
    shot->pos.x += shot->vel.x;
    shot->pos.z += shot->vel.z;
    fn_1_28BF8(&shot->model, &shot->rot);
    fn_1_28B68(&shot->model, &shot->pos);
    fn_1_192F0(1, shot->se, &shot->pos);
    fn_1_19880(1, shot->se, &shot->pos);
    trail = fn_1_1B910(0x10);
    if (trail) {
        trail = fn_1_4DA8(trail, &shot->pos);
    }
    hit = fn_1_10F80(&shot->pos, shot->owner);
    if (shot->pos.x * shot->pos.x + shot->pos.z * shot->pos.z > 2250000.0f) {
        hit = TRUE;
    }
    if (fn_1_17030(&shot->pos, 0)) {
        hit = TRUE;
    }
    if (hit) {
        fn_1_18AF8(1, 0x5BB, &shot->pos);
        burst = fn_1_1B910(0x10);
        if (burst) {
            burst = fn_1_3B84(burst, &shot->pos);
        }
        shot->dead = TRUE;
    }
}

/* Stops the shot: it goes away next frame. */
void fn_1_EC8(M725_SHOTB *shot)
{
    shot->alive = 0;
    M725_SETSTATE(shot, lbl_1_data_3C);
}

/* Stopped. */
void fn_1_F14(M725_SHOTB *shot)
{
    shot->dead = TRUE;
}

void fn_1_F20(void)
{
}

/* Stops every shot within radius of pos, with a burst; returns whether any was hit. */
u8 fn_1_F24(HuVecF *pos, float radius)
{
    M725_SHOTB *it = (M725_SHOTB *)lbl_1_bss_24.prev;
    M725_LINKNODE *end = &lbl_1_bss_24;
    u8 hit;
    HuVecF d;
    float dist;
    void *burst;

    for (hit = FALSE; (M725_LINKNODE *)it != end; it = (M725_SHOTB *)it->node.prev) {
        if (it->alive) {
            PSVECSubtract(pos, &it->pos, &d);
            dist = PSVECMag(&d);
            if (dist < radius) {
                it->alive = 0;
                M725_SETSTATE(it, lbl_1_data_3C);
                hit = TRUE;
                burst = fn_1_1B910(0x10);
                if (burst) {
                    burst = fn_1_3B84(burst, &it->pos);
                }
            }
        }
    }
    return hit;
}

/* Stops every shot, with a burst. */
void fn_1_1050(void)
{
    M725_SHOTB *it = (M725_SHOTB *)lbl_1_bss_24.prev;
    M725_LINKNODE *end;
    void *burst;

    for (end = &lbl_1_bss_24; (M725_LINKNODE *)it != end; it = (M725_SHOTB *)it->node.prev) {
        if (it->alive) {
            it->alive = 0;
            M725_SETSTATE(it, lbl_1_data_3C);
            burst = fn_1_1B910(0x10);
            if (burst) {
                burst = fn_1_3B84(burst, &it->pos);
            }
        }
    }
}

/* from m735DLL/game:fn_1_2B84 */
float fn_1_111C(float sec)
{
    return 60.0f * sec;
}

/* from m756DLL/game:fn_1_175C */
void fn_1_1130(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_1250(f, end, func);
}

/* from m756DLL/game:fn_1_175C */
void fn_1_1190(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_11F0(f, end, func);
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_11F0(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_1250(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_7028 */
void fn_1_12B0(void)
{
    M725_LINKNODE *spray = &lbl_1_bss_C;
    M725_LINKNODE *ripple = &lbl_1_bss_24;
    fn_1_26C50(spray);
    fn_1_1B740(spray, (void (*)(void *, s32))fn_1_139C, &lbl_1_bss_0);
    fn_1_26C50(ripple);
    fn_1_1B740(ripple, (void (*)(void *, s32))fn_1_1344, &lbl_1_bss_18);
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_1344(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_139C(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m781DLL/game:fn_1_360C */
float fn_1_13F4(float a, float b)
{
    s32 angA = M725_RadToAng(a);
    s32 angB = M725_RadToAng(b);
    s32 diff = M725_AngWrap(angA - angB);
    return M725_AngToRad(diff);
}

/* from m781DLL/game:fn_1_36C4 */
float fn_1_14AC(float a, float b, float max)
{
    s32 angA = M725_RadToAng(a);
    s32 angB = M725_RadToAng(b);
    float diff = M725_AngToRad(M725_AngWrap(angA - angB));
    float out;
    if (diff < -max) {
        out = -max;
    }
    else if (diff > max) {
        out = max;
    }
    else {
        out = diff;
    }
    return out;
}

/* from m779DLL/game:fn_1_156C */
double fn_1_1610(HuVecF *a, HuVecF *b)
{
    return (double)a->z * b->z + ((double)a->x * b->x + (double)a->y * b->y);
}

/* from m779DLL/game:fn_1_159C */
double fn_1_1640(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    HuVecF d;
    double len2;
    double t;

    PSVECSubtract(b, a, &d);
    len2 = M725_Dot(&d, &d);
    t = (M725_Dot(pt, &d) - M725_Dot(a, &d)) / len2;
    PSVECScale(&d, &d, t);
    PSVECAdd(a, &d, out);
    return t;
}

/* from m779DLL/game:fn_1_16EC */
u8 fn_1_1790(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    return M725_InUnit(M725_Project(a, b, pt, out));
}

/* from m779DLL/game:fn_1_18DC */
double fn_1_1980(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    if (M725_OnSegment(a, b, pt, out)) {
        float dx = pt->x - out->x;
        float dy = pt->y - out->y;
        float dz = pt->z - out->z;
        return M725_Sqrt((double)dz * dz + ((double)dx * dx + (double)dy * dy));
    }
    return -1.0;
}

/* from m748DLL/game:fn_1_DC8 */
M725_GAME *fn_1_1DE4(M725_GAME *game)
{
    fn_1_27948(&game->core);
    fn_1_2FFDC(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_48;
    game->thread.vtbl = lbl_1_data_48 + 6;
    fn_1_24804(&game->man);
    fn_1_324F0(&game->timer, 0);
    return game;
}

/* from m748DLL/game:fn_1_E3C */
M725_GAME *fn_1_1E58(M725_GAME *game, s16 del)
{
    if (game) {
        game->core.vtbl = lbl_1_data_48;
        game->thread.vtbl = lbl_1_data_48 + 6;
        fn_1_32588(&game->timer, -1);
        fn_1_24914(&game->man, -1);
        fn_1_30058(&game->thread, 0);
        fn_1_279CC(&game->core, 0);
        if (del > 0) {
            fn_1_1BA10(game);
        }
    }
    return game;
}

/* Sets up the field, the camera, the score and sprite objects, and a rider for each player:
   the solo player (group 0) and the last of the others ride alone, the others in pairs. */
void fn_1_1EF0(M725_GAME *game)
{
    void *obj;
    s32 other;
    u8 soloMade;
    s32 i;

    fn_1_2A084();
    fn_1_2B13C(OSGetTick());
    obj = fn_1_1B910(0x50);
    if (obj) {
        obj = fn_1_73A0(obj);
    }
    obj = fn_1_1B910(0x78);
    if (obj) {
        obj = fn_1_29C0(obj);
    }
    obj = fn_1_1B910(0x6C);
    if (obj) {
        obj = fn_1_7B1C(obj);
    }
    obj = fn_1_1B910(0x14);
    if (obj) {
        obj = fn_1_2580(obj);
    }
    obj = fn_1_1B910(0x1C);
    if (obj) {
        obj = fn_1_3934(obj);
    }
    other = 0;
    soloMade = FALSE;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0 && !soloMade) {
            obj = fn_1_1B910(0xE0);
            if (obj) {
                obj = fn_1_9B04(obj, i, 0, 0);
            }
            soloMade = TRUE;
        }
        else {
            if (other == 3) {
                obj = fn_1_1B910(0xE0);
                if (obj) {
                    obj = fn_1_9B04(obj, i, 0, 0);
                }
            }
            else {
                obj = fn_1_1B910(0xE0);
                if (obj) {
                    obj = fn_1_9B04(obj, i, 1, other);
                }
            }
            other++;
        }
    }
    CharEffectLayerSet(3);
}

/* Every frame: the thread, the event list, the riders' extras and the game objects. */
void fn_1_20B0(M725_GAME *game)
{
    fn_1_30104(&game->thread, 0);
    fn_1_27750();
    fn_1_A39C();
    fn_1_24DC8();
}

/* The game thread: the opening, then play until the timer runs out or the round is decided
   (after 270 seconds the timer is hidden), then the ending. */
void fn_1_20EC(M725_GAME *game)
{
    s32 bgm;
    u8 timeUp;
    s32 left;

    fn_1_178EC(1, 0x30, 0x50, 1.2f);
    fn_1_178BC(0x68, 0x7F, 5400.0f, 3400.0f);
    fn_1_2762C(0);
    fn_1_28264();
    while (!fn_1_276C4()) {
        fn_1_30188(&game->thread, 0);
    }
    bgm = HuAudBGMPlay(0x3D);
    fn_1_2762C(1);
    fn_1_27EC8();
    while (!fn_1_27F88()) {
        fn_1_30188(&game->thread, 0);
    }
    fn_1_2762C(2);
    fn_1_325DC(&game->timer, fn_1_23F8(30), 0, 0);
    fn_1_32654(&game->timer, 524.0f, 62.0f);
    fn_1_2F0DC();
    timeUp = FALSE;
    left = fn_1_23F8(270);
    while (!fn_1_2378(game)) {
        if (!timeUp && --left < 0) {
            timeUp = TRUE;
            fn_1_32784(&game->timer, 1);
        }
        fn_1_30188(&game->thread, 0);
    }
    if (timeUp) {
        fn_1_32838(&game->timer);
    }
    HuAudSStreamFadeOut(bgm, 1000);
    fn_1_2290(game);
    fn_1_282BC();
    while (TRUE) {
        fn_1_30188(&game->thread, -1);
    }
}

/* The ending: the finish, the results and the winners' jingle. */
void fn_1_2290(M725_GAME *game)
{
    M725_THREAD *th;
    s16 jingle;

    fn_1_2762C(3);
    fn_1_27F28();
    while (!fn_1_27F88()) {
        fn_1_30188(&game->thread, 0);
    }
    th = game ? &game->thread : NULL;
    fn_1_282E4(th);
    fn_1_A448();
    fn_1_A608();
    fn_1_2762C(4);
    th = game ? &game->thread : NULL;
    fn_1_28344(th);
    if (fn_1_A7C4()) {
        jingle = 0x6A;
    }
    else {
        jingle = 0x68;
    }
    HuAudJinglePlay(jingle);
    fn_1_28004();
    while (!fn_1_27F88()) {
        fn_1_30188(&game->thread, 0);
    }
}

/* from m731DLL/game:fn_1_2850 */
u8 fn_1_2378(M725_GAME *game)
{
    u8 done = 1;
    if (!fn_1_328D0(&game->timer) && !fn_1_A56C()) {
        done = 0;
    }
    return done;
}

/* The game object's clean-up: the riders, then every listener. */
void fn_1_23D4(M725_GAME *game)
{
    fn_1_984C();
    fn_1_277C0();
}

/* Seconds to frames. */
s32 fn_1_23F8(s32 sec)
{
    return sec * 60;
}

/* from m748DLL/game:fn_1_12EC */
void fn_1_2400(void)
{
    lbl_1_bss_38 = 120;
    lbl_1_bss_3C = fn_1_247C(3.5);
    lbl_1_bss_40 = fn_1_247C(3.5);
}

/* from m735DLL/game:fn_1_2B98 */
double fn_1_247C(double sec)
{
    return 60.0 * sec;
}

asm void fn_1_2490(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_20EC
}

asm void fn_1_2498(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_1E58
}

/* from m761DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M725_GAME *game = fn_1_1B910(sizeof(M725_GAME));
    M725_GAME *p;

    if (game) {
        game = fn_1_1DE4(game);
    }
    p = game;
    fn_1_27AD4(&p->core, 1, 0x2000);
}

/* from m735DLL/game:fn_1_A02C */
void fn_1_2500(void)
{
    lbl_1_bss_60 = fn_1_23F8(2);
    lbl_1_bss_64 = fn_1_247C(3.5);
    lbl_1_bss_68 = fn_1_247C(3.5);
}

M725_GUNS *fn_1_2580(M725_GUNS *guns)
{
    M725_LISTENER *l = &guns->listener;
    M725_MODEL *m;

    fn_1_26C50(&l->node);
    l->vtbl = lbl_1_data_8C;
    l->eventId = 0;
    fn_1_26D14(&l->node, &lbl_1_bss_1FC);
    m = &guns->shotA;
    lbl_1_bss_44 = m ? (M725_GUNS *)((u8 *)m - 0x10) : NULL;
    guns->listener.vtbl = lbl_1_data_78;
    fn_1_2859C(&guns->shotA, 0x670014);
    fn_1_2859C(&guns->shotB, 0x670015);
    fn_1_28A48(&guns->shotA, 1);
    fn_1_28A48(&guns->shotB, 1);
    return guns;
}

/* Deletes the shots and their models. */
M725_GUNS *fn_1_2658(M725_GUNS *guns, s16 del)
{
    if (guns) {
        guns->listener.vtbl = lbl_1_data_78;
        fn_1_270();
        fn_1_ACC();
        if (&guns->shotB && &guns->shotB) {
            fn_1_28A00(&guns->shotB, -1);
        }
        if (&guns->shotA && &guns->shotA) {
            fn_1_28A00(&guns->shotA, -1);
        }
        if (&guns->shotA) {
            lbl_1_bss_44 = NULL;
        }
        if (guns) {
            guns->listener.vtbl = lbl_1_data_8C;
            if (guns) {
                fn_1_26C5C(&guns->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1BA10(guns);
        }
    }
    return guns;
}

/* Every frame: both kinds of shot. */
void fn_1_2744(M725_GUNS *guns)
{
    fn_1_364();
    fn_1_BC0();
}

/* Fires a shot from pos along heading ang. */
void fn_1_2768(M725_GUNS *guns, HuVecF *pos, float ang)
{
    M725_SHOTA *shot = fn_1_1B910(sizeof(M725_SHOTA));
    if (shot) {
        shot = fn_1_0(shot, &guns->shotA, pos, ang);
    }
}

/* Fires player owner's shot from pos along heading ang. */
void fn_1_27C8(M725_GUNS *guns, HuVecF *pos, float ang, s32 owner)
{
    M725_SHOTB *shot = fn_1_1B910(sizeof(M725_SHOTB));
    if (shot) {
        shot = fn_1_8B0(shot, &guns->shotB, pos, ang, owner);
    }
}

/* Events: at the finish (3) every shot stops. */
void fn_1_2830(M725_GUNS *guns, s32 ch)
{
    guns->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
            break;
        case 3:
            fn_1_7E4();
            fn_1_1050();
            break;
        case 5:
            break;
    }
}

/* from m735DLL/game:fn_1_1C3C */
void *fn_1_289C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_44 = NULL;
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

/* from m735DLL/game:fn_1_1094C */
M725_LISTENER *fn_1_28F8(M725_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_8C;
        if (obj) {
            fn_1_26C5C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_2964(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

void fn_1_29BC(void)
{
}

/* from m779DLL/game:fn_1_7428, plus the shadow level */
M725_CAMOBJ *fn_1_29C0(M725_CAMOBJ *cam)
{
    M725_LISTENER *base = &cam->listener;
    M725_CAMERA *p;
    M725_SHADOW *shadow;

    M725_ListenerInit4(base);
    fn_1_26D14(&base->node, &lbl_1_bss_1FC);
    p = &cam->cam;
    if (p) {
        p = (M725_CAMERA *)((u8 *)p - 0x10);
    }
    lbl_1_bss_50 = (M725_CAMOBJ *)p;
    cam->listener.vtbl = lbl_1_data_E8;
    cam->unk34 = 0;
    cam->state = lbl_1_data_A0;
    cam->unk44 = 0;
    cam->motion = -1;
    fn_1_1EF80(&cam->debug);
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_1E2F8(&cam->debug.cam, (M725_CAMQUAT *)&lbl_1_rodata_B0);
    shadow = fn_1_1B910(0x1C4);
    if (shadow) {
        shadow = fn_1_2C0BC(shadow, 1, (HuVecF *)&lbl_1_rodata_CC, 5.0f);
    }
    cam->shadow = shadow;
    Hu3DShadowTPLvlSet(0.2f);
    return cam;
}

/* from m756DLL/game:fn_1_4298 */
M725_CAMOBJ *fn_1_2B04(M725_CAMOBJ *cam, s16 del)
{
    if (cam) {
        cam->listener.vtbl = lbl_1_data_E8;
        if (cam->shadow) {
            ((M725_SHADOW * (*)(M725_SHADOW *, s16)) cam->shadow->listener.vtbl[2])(cam->shadow, 1);
        }
        if (&cam->cam) {
            lbl_1_bss_50 = NULL;
        }
        if (cam) {
            cam->listener.vtbl = lbl_1_data_8C;
            if (cam) {
                fn_1_26C5C(&cam->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1BA10(cam);
        }
    }
    return cam;
}

/* from m779DLL/game:fn_1_7628 */
void fn_1_2BD0(M725_CAMOBJ *cam)
{
    if (Hu3DMotionEndCheck(cam->motion)) {
        fn_1_3424(cam);
        fn_1_1C5B0(&cam->cam, 1);
        cam->cam.up.x = 0.0f;
        cam->cam.up.y = 1.0f;
        cam->cam.up.z = 0.0f;
        cam->state = lbl_1_data_AC;
        cam->listener.eventId &= ~1;
    }
}

/* Frames the shadow on the field's four edges (1500 out each way). */
void fn_1_2C90(M725_CAMOBJ *cam)
{
    M725_FITVIEW view;
    M725_VECTOR targets;
    M725_VECTOR *p;
    M725_EDGES edges;
    M725_FITTARGET *t;
    s32 i;

    fn_1_1D598(&view);
    fn_1_1D6A4(&view, 1);
    p = &targets;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    edges = *(M725_EDGES *)lbl_1_rodata_E8;
    for (i = 0; i < 4; i++) {
        t = &lbl_1_bss_70[i];
        t->pos.x = edges.v[i].x;
        t->pos.y = edges.v[i].y;
        t->pos.z = edges.v[i].z;
        t->radius = 300.0f;
        fn_1_353C(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    fn_1_2C580(cam->shadow, &targets, 1);
    if (targets.data) {
        fn_1_1BA10(targets.data);
    }
}

/* from m735DLL/game:fn_1_6420 */
M725_VECTOR *fn_1_2E28(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_64B4 */
M725_VECTOR *fn_1_2EBC(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

void fn_1_2F48(void)
{
}

void fn_1_2F4C(void)
{
}

/* from m779DLL/game:fn_1_796C */
void fn_1_2F50(M725_CAMOBJ *cam)
{
    M725_CAMQUAT to;
    M725_CAMQUAT from;
    M725_CAMERA view;

    view.pos = lbl_1_rodata_11C;
    view.target = lbl_1_rodata_128;
    view.up.x = 0.0f;
    view.up.y = 1.0f;
    view.up.z = 0.0f;
    fn_1_1E398(&cam->cam, &from);
    fn_1_1E398(&view, &to);
    fn_1_1E3FC(&cam->cam, &from, &to, 0.1f);
    fn_1_1C570(&cam->cam, 1);
}

/* from m735DLL/game:fn_1_10788 */
void fn_1_3048(M725_TEAMSCORE *ts)
{
    M725_SETSTATE(ts, lbl_1_data_B8);
}

/* from m756DLL/game:fn_1_543C, with the finish state */
void fn_1_308C(M725_CAMOBJ *cam, s32 ch)
{
    switch (ch) {
        case 0:
            fn_1_33B0(cam);
            cam->state = lbl_1_data_C4;
            break;
        case 1:
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 2:
            cam->state = lbl_1_data_D0;
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 3:
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 4:
            cam->state = lbl_1_data_DC;
            cam->listener.eventId &= ~(1 << ch);
            break;
    }
}

/* Every frame: frame the shadow on the field's edges, run the camera's state and the debug camera. */
void fn_1_31FC(M725_CAMOBJ *cam)
{
    M725_FITVIEW view;
    M725_VECTOR targets;
    M725_VECTOR *p;
    M725_EDGES edges;
    M725_FITTARGET *t;
    HuVecF *e;
    s32 i;

    fn_1_1D598(&view);
    fn_1_1D6A4(&view, 1);
    p = &targets;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    edges = *(M725_EDGES *)lbl_1_rodata_E8;
    for (i = 0; i < 4; i++) {
        t = &lbl_1_bss_70[i];
        e = &edges.v[i];
        t->pos.x = e->x;
        t->pos.y = e->y;
        t->pos.z = e->z;
        t->radius = 300.0f;
        fn_1_353C(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    fn_1_2C580(cam->shadow, &targets, 1);
    if (targets.data) {
        fn_1_1BA10(targets.data);
    }
    if (fn_1_1B7C8(&cam->state)) {
        M725_CALLPTMF1(cam->state, cam);
    }
    fn_1_1EFE4(&cam->debug, 0, 1);
}

/* The camera motion from the stage file. */
void fn_1_33B0(M725_CAMOBJ *cam)
{
    s16 mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x670003, HU_MEMNUM_OVL, HEAP_MODEL));
    cam->motion = Hu3DModelCameraCreate(mot, 1);
    Hu3DModelLayerSet(cam->motion, 0);
    Hu3DCameraMotionStart(cam->motion, 1);
}

/* from m756DLL/game:fn_1_5740 */
void fn_1_3424(M725_CAMOBJ *cam)
{
    Hu3DModelKill(cam->motion);
    cam->motion = -1;
}

/* from m735DLL/game:fn_1_1C3C */
void *fn_1_345C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_50 = NULL;
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

/* from m735DLL/game:fn_1_7514 */
M725_VECTOR *fn_1_34B8(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M725_VecData(vec)) {
            M725_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_7610 */
void fn_1_353C(M725_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M725_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* from m779DLL/game:fn_1_829C */
void fn_1_38F4(void)
{
    __construct_array(lbl_1_bss_70, fn_1_3930, NULL, sizeof(M725_FITTARGET), 4);
}

void fn_1_3930(void)
{
}

/* from m756DLL/game:fn_1_5C70 */
M725_SPRITES *fn_1_3934(M725_SPRITES *spr)
{
    M725_SPRITES *self = spr;
    s32 i;

    fn_1_26C50(&self->listener.node);
    self->listener.vtbl = lbl_1_data_8C;
    self->listener.eventId = 0;
    fn_1_26D14(&self->listener.node, &lbl_1_bss_1FC);
    {
        void *m = &spr->anims[0];
        lbl_1_bss_30 = m ? (M725_SPRITES *)((u8 *)m - 0x10) : NULL;
    }
    spr->listener.vtbl = lbl_1_data_144;
    for (i = 0; i < 3; i++) {
        spr->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_138[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(spr->anims[i]);
    }
    return spr;
}

/* from m711DLL/game:fn_1_45C8, with seven effect lists and three sprites */
M725_SPRITES *fn_1_3A18(M725_SPRITES *spr, s16 del)
{
    s32 i;
    if (spr) {
        spr->listener.vtbl = lbl_1_data_144;
        fn_1_3D10();
        fn_1_5020();
        fn_1_5704();
        fn_1_5D38();
        fn_1_6498();
        fn_1_4318();
        fn_1_4910();
        for (i = 0; i < 3; i++) {
            HuSprAnimKill(spr->anims[i]);
        }
        if (spr->anims) {
            lbl_1_bss_30 = NULL;
        }
        if (spr) {
            spr->listener.vtbl = lbl_1_data_8C;
            if (spr) {
                fn_1_26C5C(&spr->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1BA10(spr);
        }
    }
    return spr;
}

/* from m756DLL/game:fn_1_5E24 */
ANIMDATA *fn_1_3AFC(s32 no)
{
    M725_SPRITES *spr = lbl_1_bss_30;
    return spr->anims[no];
}

/* from m756DLL/game:fn_1_5E5C */
void fn_1_3B34(M725_SPRITES *spr, s32 ch)
{
    spr->listener.eventId &= ~(1 << ch);
}

/* Every frame: the seven effect lists (from m711DLL/game:fn_1_46F0) */
void fn_1_3B4C(M725_SPRITES *spr)
{
    fn_1_3DE0();
    fn_1_50F0();
    fn_1_57D4();
    fn_1_5E08();
    fn_1_6568();
    fn_1_43E8();
    fn_1_49E0();
}

/* A burst of 30 sparks at pos (from m748DLL/game:fn_1_5FDC) */
M725_EFFECT *fn_1_3B84(M725_EFFECT *eff, HuVecF *pos)
{
    M725_LINKNODE *node = &eff->node;
    ANIMDATA *anim;

    fn_1_26C50(node);
    fn_1_26D14(&eff->node, &lbl_1_bss_BC);
    anim = lbl_1_bss_30->anims[2];
    eff->model = Hu3DParticleCreate(anim, 30);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 3);
    Hu3DParticleHookSet(eff->model, (void *)fn_1_3E94);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_3C50(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m756DLL/game:fn_1_601C */
M725_SPRAY *fn_1_3CA8(M725_SPRAY *spray, s16 del)
{
    if (spray) {
        M725_SprayDelete(spray);
        if (del > 0) {
            fn_1_1BA10(spray);
        }
    }
    return spray;
}

/* from m756DLL/game:fn_1_6084 */
void fn_1_3D10(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_BC)) {
        M725_LINKNODE *node = lbl_1_bss_BC.next;
        M725_SPRAY *spray = (M725_SPRAY *)node;
        if (spray) {
            M725_SprayDelete(spray);
            fn_1_1BA10(spray);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_3DE0(void)
{
    fn_1_6A98(&lbl_1_bss_BC, (void (*)(void *))fn_1_3E10);
}

/* from m748DLL/game:fn_1_627C */
void fn_1_3E10(M725_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M725_EffectDelete(eff);
    }
}

/* The burst's sparks: each flies off in a random direction at up to 1000 a second, in one of
   eight colours, spinning and fading out. */
void fn_1_3E94(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;
    GXColor *color;
    s32 alpha;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            if (!lbl_1_bss_C8) {
                lbl_1_bss_C4 = 1000.0f / fn_1_111C(1.0f);
                lbl_1_bss_C8 = 1;
            }
            data->vel.x = lbl_1_bss_C4 * fn_1_2B250(-1.0f, 1.0f);
            data->vel.y = lbl_1_bss_C4 * fn_1_2B250(-1.0f, 1.0f);
            data->vel.z = lbl_1_bss_C4 * fn_1_2B250(-1.0f, 1.0f);
            data->pos.z = 0.0f;
            data->pos.y = 0.0f;
            data->pos.x = 0.0f;
            color = (GXColor *)&lbl_1_rodata_148[fn_1_2B16C() & 7];
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
            data->color.a = color->a;
            data->zRot = 3.141592653589793 * (360.0f * fn_1_2B1F0()) / 180.0;
            data->scale = 20.0f + 100.0f * fn_1_2B1F0();
        }
    }
    for (d = particle->data; d != end; d++) {
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        alpha = d->color.a - particle->emitCnt;
        if (alpha < 0) {
            alpha = 0;
            d->scale = 0.0f;
            particle->dataCnt = -1;
        }
        d->color.a = alpha;
        d->zRot = 3.141592653589793 * (5.0 + 180.0 * (d->zRot / 3.141592653589793)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Ten sparks at pos. */
M725_EFFECT *fn_1_4160(M725_EFFECT *eff, HuVecF *pos)
{
    M725_LINKNODE *node = &eff->node;
    M725_SPRITES *spr;
    ANIMDATA *anim;

    fn_1_26C50(node);
    fn_1_26D14(&eff->node, &lbl_1_bss_D8);
    spr = lbl_1_bss_30;
    anim = spr->anims[1];
    eff->model = Hu3DParticleCreate(anim, 10);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 3);
    Hu3DParticleScaleSet(eff->model, 20.0f + 30.0f * fn_1_2B1F0());
    Hu3DParticleHookSet(eff->model, (void *)fn_1_449C);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_4258(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m756DLL/game:fn_1_601C */
M725_SPRAY *fn_1_42B0(M725_SPRAY *spray, s16 del)
{
    if (spray) {
        M725_SprayDelete(spray);
        if (del > 0) {
            fn_1_1BA10(spray);
        }
    }
    return spray;
}

/* from m756DLL/game:fn_1_6084 */
void fn_1_4318(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_D8)) {
        M725_LINKNODE *node = lbl_1_bss_D8.next;
        M725_SPRAY *spray = (M725_SPRAY *)node;
        if (spray) {
            M725_SprayDelete(spray);
            fn_1_1BA10(spray);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_43E8(void)
{
    fn_1_6AF8(&lbl_1_bss_D8, (void (*)(void *))fn_1_4418);
}

/* from m748DLL/game:fn_1_627C */
void fn_1_4418(M725_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M725_EffectDelete(eff);
    }
}

/* from m779DLL/game:fn_1_93B0 */
void fn_1_449C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            Mtx rotX;
            Mtx rotY;
            HuVecF v;
            GXColor *color;
            if (!lbl_1_bss_E0) {
                lbl_1_data_138.z = 300.0 / fn_1_247C(1.0);
                lbl_1_bss_E0 = 1;
            }
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_2B1F0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_data_138, &v);
            data->vel.x = v.x;
            data->vel.y = v.y;
            data->vel.z = v.z;
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            color = (GXColor *)&lbl_1_rodata_1A4[fn_1_2B16C() & 7];
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
            data->color.a = color->a;
            data->zRot = 3.141592653589793 * (360.0f * fn_1_2B1F0()) / 180.0;
        }
    }
    for (d = particle->data; d != end; d++) {
        s32 alpha;
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        alpha = d->color.a;
        alpha -= particle->emitCnt;
        if (alpha < 0) {
            alpha = 0;
            d->scale = 0.0f;
            particle->dataCnt = -1;
        }
        d->color.a = alpha;
        d->zRot = 3.141592653589793 * (5.0 + 180.0 * (d->zRot / 3.141592653589793)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A splash of 30 drops at pos. */
M725_EFFECT *fn_1_4770(M725_EFFECT *eff, HuVecF *pos)
{
    M725_LINKNODE *node = &eff->node;
    M725_SPRITES *spr;
    ANIMDATA *anim;

    fn_1_26C50(node);
    fn_1_26D14(&eff->node, &lbl_1_bss_F0);
    spr = lbl_1_bss_30;
    anim = spr->anims[1];
    eff->model = Hu3DParticleCreate(anim, 30);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 3);
    Hu3DParticleScaleSet(eff->model, 150.0f);
    Hu3DParticleHookSet(eff->model, (void *)fn_1_4A94);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_4850(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m756DLL/game:fn_1_601C */
M725_SPRAY *fn_1_48A8(M725_SPRAY *spray, s16 del)
{
    if (spray) {
        M725_SprayDelete(spray);
        if (del > 0) {
            fn_1_1BA10(spray);
        }
    }
    return spray;
}

/* from m756DLL/game:fn_1_6084 */
void fn_1_4910(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_F0)) {
        M725_LINKNODE *node = lbl_1_bss_F0.next;
        M725_SPRAY *spray = (M725_SPRAY *)node;
        if (spray) {
            M725_SprayDelete(spray);
            fn_1_1BA10(spray);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_49E0(void)
{
    fn_1_6B58(&lbl_1_bss_F0, (void (*)(void *))fn_1_4A10);
}

/* from m748DLL/game:fn_1_627C */
void fn_1_4A10(M725_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M725_EffectDelete(eff);
    }
}

/* A splash's drops: each flies off at 300 to 700 a second in a random direction, in one of
   eight colours, shrinking by 700 a second until gone. */
void fn_1_4A94(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;
    HuVecF dir;
    HuVecF v;
    float frames;
    Mtx rotX;
    Mtx rotY;
    GXColor *color;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            dir.y = 0.0f;
            dir.x = 0.0f;
            frames = fn_1_111C(1.0f);
            dir.z = (300.0 + 400.0 * fn_1_2B1F0()) / frames;
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_2B1F0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &dir, &v);
            data->vel.x = v.x;
            data->vel.y = v.y;
            data->vel.z = v.z;
            data->pos.z = 0.0f;
            data->pos.y = 0.0f;
            data->pos.x = 0.0f;
            data->scale = 300.0f;
            color = (GXColor *)&lbl_1_rodata_1E8[fn_1_2B16C() & 7];
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
            data->color.a = color->a;
            data->zRot = 3.141592653589793 * (360.0f * fn_1_2B1F0()) / 180.0;
        }
    }
    for (d = particle->data; d != end; d++) {
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        if ((d->scale = d->scale - 700.0 / fn_1_111C(1.0f)) < 0.0f) {
            d->scale = 0.0f;
            particle->dataCnt = -1;
        }
        d->zRot = 3.141592653589793 * (5.0 + 180.0 * (d->zRot / 3.141592653589793)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A puff near pos (up to 25 off). */
M725_EFFECT *fn_1_4DA8(M725_EFFECT *eff, HuVecF *pos)
{
    M725_LINKNODE *node = &eff->node;
    M725_SPRITES *spr;
    ANIMDATA *anim;
    HuVecF at;

    fn_1_26C50(node);
    fn_1_26D14(&eff->node, &lbl_1_bss_104);
    spr = lbl_1_bss_30;
    anim = spr->anims[1];
    eff->model = Hu3DParticleCreate(anim, 1);
    at = *pos;
    at.x += 25.0f * fn_1_2B250(-1.0f, 1.0f);
    at.y += 25.0f * fn_1_2B250(-1.0f, 1.0f);
    at.z += 25.0f * fn_1_2B250(-1.0f, 1.0f);
    Hu3DModelPosSetV(eff->model, &at);
    Hu3DModelLayerSet(eff->model, 3);
    Hu3DParticleScaleSet(eff->model, 100.0f + 50.0f * fn_1_2B1F0());
    Hu3DParticleHookSet(eff->model, (void *)fn_1_51A4);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_4F60(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m756DLL/game:fn_1_601C */
M725_SPRAY *fn_1_4FB8(M725_SPRAY *spray, s16 del)
{
    if (spray) {
        M725_SprayDelete(spray);
        if (del > 0) {
            fn_1_1BA10(spray);
        }
    }
    return spray;
}

/* from m756DLL/game:fn_1_6084 */
void fn_1_5020(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_104)) {
        M725_LINKNODE *node = lbl_1_bss_104.next;
        M725_SPRAY *spray = (M725_SPRAY *)node;
        if (spray) {
            M725_SprayDelete(spray);
            fn_1_1BA10(spray);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_50F0(void)
{
    fn_1_6BB8(&lbl_1_bss_104, (void (*)(void *))fn_1_5120);
}

/* from m748DLL/game:fn_1_627C */
void fn_1_5120(M725_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M725_EffectDelete(eff);
    }
}

/* A fire puff: a red flame that turns yellow then white as it shrinks by 5 a frame. */
void fn_1_51A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;
    Mtx rotX;
    Mtx rotY;
    HuVecF v;
    s32 g;
    s32 b;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_2B1F0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_rodata_228, &v);
            data->vel.x = 0.0f;
            data->vel.y = 0.0f;
            data->vel.z = 0.0f;
            data->pos.x = v.x;
            data->pos.y = v.y;
            data->pos.z = v.z;
            data->color.r = lbl_1_rodata_234.r;
            data->color.g = lbl_1_rodata_234.g;
            data->color.b = lbl_1_rodata_234.b;
            data->color.a = lbl_1_rodata_234.a;
            data->zRot = 3.141592653589793 * (360.0f * fn_1_2B1F0()) / 180.0;
        }
    }
    for (d = particle->data; d != end; d++) {
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        g = d->color.g + 0x40;
        if (g > 0xFF) {
            g = 0xFF;
        }
        d->color.g = g;
        if (g == 0xFF) {
            b = d->color.b + 0x40;
            if (b > 0xFF) {
                b = 0xFF;
            }
            d->color.b = b;
        }
        d->zRot = 3.141592653589793 * (5.0 + 180.0 * (d->zRot / 3.141592653589793)) / 180.0;
        if ((d->scale = d->scale - 5.0f) < 0.0f) {
            d->scale = 0.0f;
            particle->dataCnt = -1;
        }
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A puff near pos (up to 40 off). */
M725_EFFECT *fn_1_548C(M725_EFFECT *eff, HuVecF *pos)
{
    M725_LINKNODE *node = &eff->node;
    M725_SPRITES *spr;
    ANIMDATA *anim;
    HuVecF at;

    fn_1_26C50(node);
    fn_1_26D14(&eff->node, &lbl_1_bss_118);
    spr = lbl_1_bss_30;
    anim = spr->anims[1];
    eff->model = Hu3DParticleCreate(anim, 1);
    at = *pos;
    at.x += 40.0f * fn_1_2B250(-1.0f, 1.0f);
    at.y += 40.0f * fn_1_2B250(-1.0f, 1.0f);
    at.z += 40.0f * fn_1_2B250(-1.0f, 1.0f);
    Hu3DModelPosSetV(eff->model, &at);
    Hu3DModelLayerSet(eff->model, 3);
    Hu3DParticleScaleSet(eff->model, 60.0f + 150.0f * fn_1_2B1F0());
    Hu3DParticleHookSet(eff->model, (void *)fn_1_5888);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_5644(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m756DLL/game:fn_1_601C */
M725_SPRAY *fn_1_569C(M725_SPRAY *spray, s16 del)
{
    if (spray) {
        M725_SprayDelete(spray);
        if (del > 0) {
            fn_1_1BA10(spray);
        }
    }
    return spray;
}

/* from m756DLL/game:fn_1_6084 */
void fn_1_5704(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_118)) {
        M725_LINKNODE *node = lbl_1_bss_118.next;
        M725_SPRAY *spray = (M725_SPRAY *)node;
        if (spray) {
            M725_SprayDelete(spray);
            fn_1_1BA10(spray);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_57D4(void)
{
    fn_1_6C18(&lbl_1_bss_118, (void (*)(void *))fn_1_5804);
}

/* from m748DLL/game:fn_1_627C */
void fn_1_5804(M725_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M725_EffectDelete(eff);
    }
}

/* A bigger fire puff: it drifts twice as fast and changes colour half as fast as fn_1_51A4. */
void fn_1_5888(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;
    Mtx rotX;
    Mtx rotY;
    HuVecF v;
    s32 g;
    s32 b;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_2B1F0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_rodata_244, &v);
            data->vel.x = 0.0f;
            data->vel.y = 0.0f;
            data->vel.z = 0.0f;
            data->pos.x = v.x;
            data->pos.y = v.y;
            data->pos.z = v.z;
            data->color.r = lbl_1_rodata_250.r;
            data->color.g = lbl_1_rodata_250.g;
            data->color.b = lbl_1_rodata_250.b;
            data->color.a = lbl_1_rodata_250.a;
            data->zRot = 3.141592653589793 * (360.0f * fn_1_2B1F0()) / 180.0;
        }
    }
    for (d = particle->data; d != end; d++) {
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        g = d->color.g + 0x20;
        if (g > 0xFF) {
            g = 0xFF;
        }
        d->color.g = g;
        if (g == 0xFF) {
            b = d->color.b + 0x20;
            if (b > 0xFF) {
                b = 0xFF;
            }
            d->color.b = b;
        }
        d->zRot = 3.141592653589793 * (5.0 + 180.0 * (d->zRot / 3.141592653589793)) / 180.0;
        if ((d->scale = d->scale - 5.0f) < 0.0f) {
            d->scale = 0.0f;
            particle->dataCnt = -1;
        }
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A ring at pos. */
M725_EFFECT *fn_1_5B80(M725_EFFECT *eff, HuVecF *pos)
{
    M725_LINKNODE *node = &eff->node;
    M725_SPRITES *spr;
    ANIMDATA *anim;

    fn_1_26C50(node);
    fn_1_26D14(&eff->node, &lbl_1_bss_12C);
    spr = lbl_1_bss_30;
    anim = spr->anims[0];
    eff->model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 3);
    Hu3DParticleScaleSet(eff->model, 50.0f + 150.0f * fn_1_2B1F0());
    Hu3DParticleHookSet(eff->model, (void *)fn_1_5EBC);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_5C78(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m756DLL/game:fn_1_601C */
M725_SPRAY *fn_1_5CD0(M725_SPRAY *spray, s16 del)
{
    if (spray) {
        M725_SprayDelete(spray);
        if (del > 0) {
            fn_1_1BA10(spray);
        }
    }
    return spray;
}

/* from m756DLL/game:fn_1_6084 */
void fn_1_5D38(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_12C)) {
        M725_LINKNODE *node = lbl_1_bss_12C.next;
        M725_SPRAY *spray = (M725_SPRAY *)node;
        if (spray) {
            M725_SprayDelete(spray);
            fn_1_1BA10(spray);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_5E08(void)
{
    fn_1_6C78(&lbl_1_bss_12C, (void (*)(void *))fn_1_5E38);
}

/* from m748DLL/game:fn_1_627C */
void fn_1_5E38(M725_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M725_EffectDelete(eff);
    }
}

/* A ring of yellow sparks: each starts up to 300 out and flies at up to 1000 a second,
   fading through red and growing by 10 a frame. */
void fn_1_5EBC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;
    HuVecF dir;
    HuVecF v;
    float frames;
    Mtx rotX;
    Mtx rotY;
    s32 r;
    s32 g;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 300.0 * fn_1_2B1F0();
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_2B1F0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &dir, &v);
            data->pos.x = v.x;
            data->pos.y = v.y;
            data->pos.z = v.z;
            dir.x = 0.0f;
            dir.y = 0.0f;
            frames = fn_1_111C(1.0f);
            dir.z = 1000.0 * fn_1_2B1F0() / frames;
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_2B1F0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &dir, &v);
            data->vel.x = v.x;
            data->vel.y = v.y;
            data->vel.z = v.z;
            data->color.r = lbl_1_rodata_254.r;
            data->color.g = lbl_1_rodata_254.g;
            data->color.b = lbl_1_rodata_254.b;
            data->color.a = lbl_1_rodata_254.a;
            data->zRot = 3.141592653589793 * (360.0f * fn_1_2B1F0()) / 180.0;
        }
    }
    for (d = particle->data; d != end; d++) {
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        r = d->color.r;
        g = d->color.g;
        a = d->color.a;
        g -= 0x20;
        if (g < 0) {
            g = 0;
        }
        if (g == 0 && (r -= 0x20) < 0) {
            r = 0;
        }
        if (r == 0 && (a -= 0x20) < 0) {
            a = 0;
        }
        if (a == 0) {
            d->scale = 0.0f;
            particle->dataCnt = -1;
        }
        d->color.r = r;
        d->color.g = g;
        d->color.a = a;
        d->zRot = 3.141592653589793 * (5.0 + 180.0 * (d->zRot / 3.141592653589793)) / 180.0;
        d->scale += 10.0f;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A small ring at pos. */
M725_EFFECT *fn_1_62E0(M725_EFFECT *eff, HuVecF *pos)
{
    M725_LINKNODE *node = &eff->node;
    M725_SPRITES *spr;
    ANIMDATA *anim;

    fn_1_26C50(node);
    fn_1_26D14(&eff->node, &lbl_1_bss_140);
    spr = lbl_1_bss_30;
    anim = spr->anims[0];
    eff->model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 3);
    Hu3DParticleScaleSet(eff->model, 30.0f + 50.0f * fn_1_2B1F0());
    Hu3DParticleHookSet(eff->model, (void *)fn_1_661C);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_63D8(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m756DLL/game:fn_1_601C */
M725_SPRAY *fn_1_6430(M725_SPRAY *spray, s16 del)
{
    if (spray) {
        M725_SprayDelete(spray);
        if (del > 0) {
            fn_1_1BA10(spray);
        }
    }
    return spray;
}

/* from m756DLL/game:fn_1_6084 */
void fn_1_6498(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_140)) {
        M725_LINKNODE *node = lbl_1_bss_140.next;
        M725_SPRAY *spray = (M725_SPRAY *)node;
        if (spray) {
            M725_SprayDelete(spray);
            fn_1_1BA10(spray);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_6568(void)
{
    fn_1_6CD8(&lbl_1_bss_140, (void (*)(void *))fn_1_6598);
}

/* from m748DLL/game:fn_1_627C */
void fn_1_6598(M725_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M725_EffectDelete(eff);
    }
}

/* Smoke: grey puffs that rise and drift, lighten, fade with time and grow by 5 a frame. */
void fn_1_661C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;
    HuVecF v;
    float frames;
    Mtx rotX;
    Mtx rotY;
    s32 c;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_2B1F0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_rodata_264, &v);
            v.y = 100.0f + v.y * 0.5f;
            data->pos.x = v.x;
            data->pos.y = v.y;
            data->pos.z = v.z;
            frames = fn_1_247C(1.0);
            data->vel.x = 100.0f * (fn_1_2B1F0() - 0.5f) / frames;
            frames = fn_1_247C(1.0);
            data->vel.z = 100.0f * (fn_1_2B1F0() - 0.5f) / frames;
            frames = fn_1_247C(1.0);
            data->vel.y = 100.0f * (0.5f + 1.5f * fn_1_2B1F0()) / frames;
            data->color.r = lbl_1_rodata_270.r;
            data->color.g = lbl_1_rodata_270.g;
            data->color.b = lbl_1_rodata_270.b;
            data->color.a = lbl_1_rodata_270.a;
            data->zRot = 3.141592653589793 * (360.0f * fn_1_2B1F0()) / 180.0;
        }
    }
    for (d = particle->data; d != end; d++) {
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        c = d->color.r + 8;
        if (c > 0xFF) {
            c = 0xFF;
        }
        d->color.b = c;
        d->color.g = c;
        d->color.r = c;
        a = (float)d->color.a - (float)particle->emitCnt / 10.0;
        if (a < 0) {
            a = 0;
            d->scale = 0.0f;
            particle->dataCnt = -1;
        }
        d->color.a = a;
        d->zRot = 3.141592653589793 * (5.0 + 180.0 * (d->zRot / 3.141592653589793)) / 180.0;
        d->scale += 5.0f;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* from m735DLL/game:fn_1_1C3C */
void *fn_1_6A3C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

/* from m756DLL/game:fn_1_175C */
void fn_1_6A98(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_6F78(f, end, func);
}

/* from m756DLL/game:fn_1_175C */
void fn_1_6AF8(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_6F18(f, end, func);
}

/* from m756DLL/game:fn_1_175C */
void fn_1_6B58(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_6EB8(f, end, func);
}

/* from m756DLL/game:fn_1_175C */
void fn_1_6BB8(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_6E58(f, end, func);
}

/* from m756DLL/game:fn_1_175C */
void fn_1_6C18(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_6DF8(f, end, func);
}

/* from m756DLL/game:fn_1_175C */
void fn_1_6C78(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_6D98(f, end, func);
}

/* from m756DLL/game:fn_1_175C */
void fn_1_6CD8(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_6D38(f, end, func);
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_6D38(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_6D98(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_6DF8(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_6E58(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_6EB8(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_6F18(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_6F78(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* The seven effect lists, each registered for clean-up at exit. */
void fn_1_6FD8(void)
{
    M725_LINKNODE *head;

    head = &lbl_1_bss_BC;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_7348, &lbl_1_bss_B0);
    head = &lbl_1_bss_D8;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_72F0, &lbl_1_bss_CC);
    head = &lbl_1_bss_F0;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_7298, &lbl_1_bss_E4);
    head = &lbl_1_bss_104;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_7240, &lbl_1_bss_F8);
    head = &lbl_1_bss_118;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_71E8, &lbl_1_bss_10C);
    head = &lbl_1_bss_12C;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_7190, &lbl_1_bss_120);
    head = &lbl_1_bss_140;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_7138, &lbl_1_bss_134);
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_7138(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_7190(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_71E8(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_7240(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_7298(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_72F0(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_7348(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* The field: the pieces start high above their places, the first 2.5 seconds' fall up and
   each next one half a second later. */
M725_STAGE *fn_1_73A0(M725_STAGE *field)
{
    M725_LISTENER *l = &field->listener;
    M725_MODEL *m;
    float y;
    s32 i;

    fn_1_26C50(&l->node);
    l->vtbl = lbl_1_data_8C;
    l->eventId = 0;
    fn_1_26D14(&l->node, &lbl_1_bss_1FC);
    m = &field->stage;
    lbl_1_bss_4C = m ? (M725_STAGE *)((u8 *)m - 0x10) : NULL;
    field->listener.vtbl = lbl_1_data_158;
    fn_1_2859C(&field->stage, 0x670000);
    fn_1_2859C(&field->pieces[0], 0x670001);
    fn_1_2859C(&field->pieces[1], 0x670002);
    fn_1_2859C(&field->pieces[2], 0x670002);
    fn_1_2859C(&field->pieces[3], 0x670002);
    fn_1_28DDC(&field->stage, 1);
    fn_1_28A48(&field->stage, 0x40000001);
    fn_1_28A48(&field->stage, 0x40000040);
    fn_1_28F00(&field->stage, 0);
    y = -lbl_1_bss_148 * fn_1_111C(2.5f);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            field->piecePos[i].x = -625.0f;
            field->piecePos[i].y = y;
            field->piecePos[i].z = 0.0f;
        }
        else {
            field->piecePos[i].x = 640.0f;
            field->piecePos[i].y = y;
            field->piecePos[i].z = (i - 1) * 632 - 632;
        }
        y += lbl_1_bss_148 * fn_1_111C(0.5f);
    }
    fn_1_28DDC(&field->pieces[0], 1);
    fn_1_28A48(&field->pieces[0], 0x40000001);
    fn_1_28A48(&field->pieces[0], 0x40000040);
    fn_1_295C8(&field->pieces[0]);
    fn_1_28DDC(&field->pieces[1], 1);
    fn_1_28A48(&field->pieces[1], 0x40000001);
    fn_1_28A48(&field->pieces[1], 0x40000040);
    fn_1_295C8(&field->pieces[1]);
    fn_1_28DDC(&field->pieces[2], 1);
    fn_1_28A48(&field->pieces[2], 0x40000001);
    fn_1_28A48(&field->pieces[2], 0x40000040);
    fn_1_295C8(&field->pieces[2]);
    fn_1_28DDC(&field->pieces[3], 1);
    fn_1_28A48(&field->pieces[3], 0x40000001);
    fn_1_28A48(&field->pieces[3], 0x40000040);
    fn_1_295C8(&field->pieces[3]);
    field->landed[3] = 0;
    field->landed[2] = 0;
    field->landed[1] = 0;
    field->landed[0] = 0;
    lbl_1_bss_14C = 1;
    lbl_1_bss_150 = fn_1_1786C(0x5B0);
    return field;
}

/* Deletes the field. */
M725_STAGE *fn_1_76D0(M725_STAGE *field, s16 del)
{
    if (field) {
        field->listener.vtbl = lbl_1_data_158;
        if (&field->pieces[3] && &field->pieces[3]) {
            fn_1_28A00(&field->pieces[3], -1);
        }
        if (&field->pieces[2] && &field->pieces[2]) {
            fn_1_28A00(&field->pieces[2], -1);
        }
        if (&field->pieces[1] && &field->pieces[1]) {
            fn_1_28A00(&field->pieces[1], -1);
        }
        if (&field->pieces[0] && &field->pieces[0]) {
            fn_1_28A00(&field->pieces[0], -1);
        }
        if (&field->stage && &field->stage) {
            fn_1_28A00(&field->stage, -1);
        }
        if (&field->stage) {
            lbl_1_bss_4C = NULL;
        }
        if (field) {
            field->listener.vtbl = lbl_1_data_8C;
            if (field) {
                fn_1_26C5C(&field->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1BA10(field);
        }
    }
    return field;
}

/* Every frame: drop the pieces; each lands with a sound, and once all four are down the
   falling sound stops. */
void fn_1_7820(M725_STAGE *field)
{
    s32 i;
    s32 n;

    for (i = 0; i < 4; i++) {
        field->piecePos[i].y += lbl_1_bss_148;
        if (field->piecePos[i].y > 0.0f) {
            field->piecePos[i].y = 0.0f;
            if (!field->landed[i]) {
                field->landed[i] = 1;
                if (i == 0) {
                    fn_1_1786C(0x5B1);
                }
                else {
                    fn_1_1786C(0x5B2);
                }
            }
        }
    }
    if (lbl_1_bss_14C) {
        n = 0;
        for (i = 0; i < 4; i++) {
            if (field->landed[i] == 1) {
                n++;
            }
        }
        if (n == 4) {
            lbl_1_bss_14C = 1;
            fn_1_17894(lbl_1_bss_150);
        }
    }
    fn_1_28B68(&field->pieces[0], &field->piecePos[0]);
    fn_1_28B68(&field->pieces[1], &field->piecePos[1]);
    fn_1_28B68(&field->pieces[2], &field->piecePos[2]);
    fn_1_28B68(&field->pieces[3], &field->piecePos[3]);
}

/* from m756DLL/game:fn_1_CC8 */
void fn_1_799C(M725_STAGE *crowd, s32 ch)
{
    crowd->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

/* from m735DLL/game:fn_1_1C3C */
void *fn_1_79C4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_4C = NULL;
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

/* The pieces' fall: 500 a second. */
void fn_1_7A20(void)
{
    lbl_1_bss_148 = 500.0 / fn_1_247C(1.0);
}

/* A random place up to 1000 from the middle. */
void fn_1_7A6C(HuVecF *out)
{
    HuVecF v;
    Mtx rot;

    v.y = 0.0f;
    v.x = 0.0f;
    v.z = 100.0 * (10.0 * fn_1_2B1F0());
    PSMTXRotRad(rot, 'y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
    PSMTXMultVec(rot, &v, out);
}

/* The item spots: seven random places, spread apart, each with an item. */
M725_SPOTS *fn_1_7B1C(M725_SPOTS *spots)
{
    M725_LISTENER *l = &spots->listener;
    M725_MODEL *m;
    HuVecF v;
    Mtx rot;
    s32 i;
    void *item;

    fn_1_26C50(&l->node);
    l->vtbl = lbl_1_data_8C;
    l->eventId = 0;
    fn_1_26D14(&l->node, &lbl_1_bss_1FC);
    m = &spots->hook;
    lbl_1_bss_48 = m ? (M725_SPOTS *)((u8 *)m - 0x10) : NULL;
    fn_1_28680(&spots->hook, (HU3D_MODEL_HOOK)fn_1_97B8);
    spots->listener.vtbl = lbl_1_data_170;
    fn_1_2859C(&spots->item, 0x670004);
    fn_1_28F88(&spots->hook, spots);
    fn_1_28DDC(&spots->hook, 2);
    for (i = 0; i < 7; i++) {
        v.y = 0.0f;
        v.x = 0.0f;
        v.z = 100.0 * (10.0 * fn_1_2B1F0());
        PSMTXRotRad(rot, 'y', 0.017453292f * (360.0f * fn_1_2B1F0() - 180.0f));
        PSMTXMultVec(rot, &v, &spots->spots[i]);
    }
    fn_1_8724(spots);
    for (i = 0; i < 7; i++) {
        item = fn_1_1B910(0x3C);
        if (item) {
            item = fn_1_14DF8(item, &spots->item, &spots->spots[i], i);
        }
    }
    fn_1_28A48(&spots->item, 1);
    return spots;
}

/* Deletes the items and the spots. */
M725_SPOTS *fn_1_7CEC(M725_SPOTS *spots, s16 del)
{
    if (spots) {
        spots->listener.vtbl = lbl_1_data_170;
        fn_1_14F88();
        if (&spots->item && &spots->item) {
            fn_1_28A00(&spots->item, -1);
        }
        if (&spots->hook && &spots->hook) {
            fn_1_28A00(&spots->hook, -1);
        }
        if (&spots->hook) {
            lbl_1_bss_48 = NULL;
        }
        if (spots) {
            spots->listener.vtbl = lbl_1_data_8C;
            if (spots) {
                fn_1_26C5C(&spots->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1BA10(spots);
        }
    }
    return spots;
}

void fn_1_7DD4(HuVecF *pos)
{
    M725_SpotClamp(pos);
}

void fn_1_82A0(M725_SPOTS *spots, HuVecF *a, HuVecF *b, HuVecF *outA, HuVecF *outB)
{
    M725_SpotPush(spots, a, b, outA, outB);
}

/* Spreads the item spots out: ten passes of pushing every pair apart, each time keeping both
   off the blocks and inside the ring. */
void fn_1_8724(M725_SPOTS *spots)
{
    s32 pass;
    s32 i;
    s32 j;
    HuVecF pushA;
    HuVecF pushB;

    for (pass = 0; pass < 10; pass++) {
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 7; j++) {
                M725_SpotPush(spots, &spots->spots[i], &spots->spots[j], &pushA, &pushB);
                spots->spots[i].x += pushA.x;
                spots->spots[i].z += pushA.z;
                spots->spots[j].x += pushB.x;
                spots->spots[j].z += pushB.z;
                M725_SpotClamp(&spots->spots[j]);
                M725_SpotClamp(&spots->spots[i]);
            }
        }
    }
}

/* The item spots' frame: every item moves. */
void fn_1_9730(M725_SPOTS *spots)
{
    fn_1_15074();
}

/* The item spots' events: at the finish (3) every item is taken. */
void fn_1_9750(M725_SPOTS *spots, s32 ch)
{
    spots->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
            break;
        case 3:
            fn_1_1524C();
            break;
        case 5:
            break;
    }
}

void fn_1_97B8(void)
{
}

void fn_1_97BC(void)
{
}

/* from m735DLL/game:fn_1_1C3C */
void *fn_1_97C0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_48 = NULL;
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

/* The first player on the list. */
M725_LINKNODE *fn_1_981C(void)
{
    M725_LINKNODE *first = lbl_1_bss_190.prev;
    return first;
}

/* The players' list. */
M725_LINKNODE *fn_1_9840(void)
{
    return &lbl_1_bss_190;
}

/* from m756DLL/game:fn_1_8220 */
void fn_1_984C(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_190)) {
        M725_LINKNODE *node = lbl_1_bss_190.next;
        fn_1_A02C((M725_PILOT *)node, 1);
    }
}

void fn_1_98F0(HuVecF *pos, s32 side, s32 index)
{
    M725_StartPos(pos, side, index);
}

/* Starts the player's machine sound, or moves it with the player. */
void fn_1_9A28(M725_PILOT *player)
{
    if (!player->seOn) {
        player->seOn = TRUE;
        if (player->side == 0) {
            player->seNo = fn_1_18AF8(1, 0x5B3, &player->pos);
        }
        else {
            player->seNo = fn_1_18AF8(1, 0x5B7, &player->pos);
        }
    }
    else {
        fn_1_192F0(1, player->seNo, &player->pos);
        fn_1_19880(1, player->seNo, &player->pos);
    }
}

void fn_1_9AC0(M725_PILOT *player)
{
    M725_PlayerSeStop(player);
}

/* A player: its model, lives, motions and machine. */
M725_PILOT *fn_1_9B04(M725_PILOT *player, s32 no, s32 side, s32 index)
{
    M725_ICONROW *lives;
    M725_SOLOGEAR *solo;
    M725_TEAMGEAR *team;
    s32 n;

    fn_1_26C50(&player->node);
    player->unk8 = 0;
    player->winner = 0;
    player->unk48 = 0;
    player->seNo = 0;
    player->unk5C = 0;
    player->no = no;
    player->side = side;
    player->index = index;
    fn_1_28788(&player->chr, GwPlayerConf[no].charNo, 1);
    player->unk84 = 0;
    player->dead = 0;
    player->blink = 0;
    player->out = 0;
    player->comTimer = 0;
    player->vibSmall = 0;
    player->vibBig = 0;
    player->reload = 0;
    player->recoil = 0;
    M725_VecInit(&player->motions);
    lives = fn_1_1B910(sizeof(M725_ICONROW));
    if (lives) {
        lives = fn_1_2E7C8(lives, side == 0 ? 10 : 3, GwPlayerConf[no].charNo, (u32 *)lbl_1_rodata_360);
    }
    player->lives = lives;
    fn_1_26D14(&player->node, &lbl_1_bss_190);
    player->charNo = GwPlayerConf[player->no].charNo;
    player->comDif = GwPlayerConf[player->no].comDif;
    player->padNo = GwPlayerConf[player->no].type ? -1 : GwPlayerConf[player->no].padNo;
    player->motion = -1;
    player->motions.size = 0;
    fn_1_BB38(&player->motions, 7);
    fn_1_A320(player, 0xB00000);
    fn_1_A320(player, 0xB00006);
    fn_1_A320(player, 0xAA0031);
    fn_1_A320(player, 0xB00013);
    fn_1_A320(player, 0xAA009B);
    fn_1_A320(player, 0xAA009C);
    fn_1_A320(player, 0xAA009D);
    CharMotionDataClose(player->charNo);
    M725_StartPos(&player->pos, player->side, player->index);
    fn_1_28DDC(&player->chr, 2);
    fn_1_28E14(&player->chr, 1);
    fn_1_28B68(&player->chr, &player->pos);
    player->yawTarget = 0.0f;
    player->yaw = 0.0f;
    player->speed = 0.0f;
    if (player->side == 0) {
        player->team = NULL;
        solo = fn_1_1B910(sizeof(M725_SOLOGEAR));
        if (solo) {
            solo = fn_1_12B4C(solo);
        }
        player->solo = solo;
        fn_1_11820(player);
    }
    else {
        player->solo = NULL;
        team = fn_1_1B910(sizeof(M725_TEAMGEAR));
        if (team) {
            team = fn_1_CFF4(team, player->no);
        }
        player->team = team;
        fn_1_BE1C(player);
    }
    fn_1_2EB90(player->lives, side == 0 ? 10 : 3);
    n = (player->side != 0) * (player->index + 1);
    fn_1_2EF1C(player->lives, lbl_1_rodata_398[n].x, lbl_1_rodata_398[n].y);
    fn_1_2E5A4(&player->lives->box, no);
    M725_SETSTATE(player, lbl_1_data_188);
    return player;
}

/* Deletes a player: its machine, lives, motions and model. */
M725_PILOT *fn_1_A02C(M725_PILOT *player, s16 del)
{
    M725_SOLOGEAR *solo;
    M725_TEAMGEAR *team;

    if (player) {
        if (player->solo) {
            solo = player->solo;
            if (solo) {
                if (&solo->models[4] && &solo->models[4]) {
                    fn_1_28A00(&solo->models[4], -1);
                }
                if (&solo->models[3] && &solo->models[3]) {
                    fn_1_28A00(&solo->models[3], -1);
                }
                if (&solo->models[2] && &solo->models[2]) {
                    fn_1_28A00(&solo->models[2], -1);
                }
                if (&solo->models[1] && &solo->models[1]) {
                    fn_1_28A00(&solo->models[1], -1);
                }
                if (&solo->models[0] && &solo->models[0]) {
                    fn_1_28A00(&solo->models[0], -1);
                }
                fn_1_1BA10(solo);
            }
        }
        if (player->team) {
            team = player->team;
            if (team) {
                if (&team->models[6] && &team->models[6]) {
                    fn_1_28A00(&team->models[6], -1);
                }
                if (&team->models[5] && &team->models[5]) {
                    fn_1_28A00(&team->models[5], -1);
                }
                if (&team->models[4] && &team->models[4]) {
                    fn_1_28A00(&team->models[4], -1);
                }
                if (&team->models[3] && &team->models[3]) {
                    fn_1_28A00(&team->models[3], -1);
                }
                if (&team->models[2] && &team->models[2]) {
                    fn_1_28A00(&team->models[2], -1);
                }
                if (&team->models[1] && &team->models[1]) {
                    fn_1_28A00(&team->models[1], -1);
                }
                if (&team->models[0] && &team->models[0]) {
                    fn_1_28A00(&team->models[0], -1);
                }
                fn_1_1BA10(team);
            }
        }
        if (&player->lives && player->lives) {
            M725_VDEL(player->lives, 1);
        }
        if (&player->motions && &player->motions && &player->motions) {
            if (M725_VecData(&player->motions)) {
                M725_VecFree(&player->motions);
            }
        }
        if (&player->chr && &player->chr) {
            fn_1_28A00(&player->chr, -1);
        }
        if (player) {
            fn_1_26C5C(&player->node, 0);
        }
        if (del > 0) {
            fn_1_1BA10(player);
        }
    }
    return player;
}

/* Loads one of the character's motions and keeps it in the player's list. */
s16 fn_1_A320(M725_PILOT *player, u32 dataNum)
{
    s16 mot = CharMotionCreate(player->charNo, dataNum);
    s16 *end = (s16 *)player->motions.data + player->motions.size;
    fn_1_B788(&player->motions, end, 1, &mot);
    return mot;
}

/* from m748DLL/game:fn_1_96FC */
void fn_1_A39C(void)
{
    M725_LINKNODE *first;

    fn_1_BD5C(&lbl_1_bss_190, (void (*)(void *))fn_1_A988);
    fn_1_BD5C(&lbl_1_bss_190, (void (*)(void *))fn_1_A9E0);
    fn_1_BD5C(&lbl_1_bss_190, (void (*)(void *))fn_1_AA08);
    first = lbl_1_bss_190.prev;
    if (first != &lbl_1_bss_190) {
        fn_1_26CC0(first);
        fn_1_26D14(first, &lbl_1_bss_190);
    }
}

/* Marks the winners: the side with lives left (both or neither: nobody). */
void fn_1_A448(void)
{
    M725_LINKNODE *node;
    M725_PILOT *player;
    M725_PILOT *solo;
    M725_PILOT *team[3];
    s32 soloLeft = 0;
    s32 teamLeft = 0;
    s32 n = 0;
    s32 i;

    for (node = lbl_1_bss_190.prev; node != &lbl_1_bss_190; node = node->prev) {
        player = (M725_PILOT *)node;
        if (player->side == 0) {
            soloLeft = player->score;
            solo = player;
        }
        else {
            teamLeft += player->score;
            team[n++] = player;
        }
    }
    if (soloLeft > 0 && teamLeft > 0) {
        return;
    }
    if (soloLeft == 0 && teamLeft == 0) {
        return;
    }
    if (soloLeft > 0) {
        solo->winner = TRUE;
        fn_1_27DE0(solo->no);
    }
    else {
        for (i = 0; i < 3; i++) {
            team[i]->winner = TRUE;
            fn_1_27DE0(team[i]->no);
        }
    }
}

/* TRUE once one side has nothing left. */
u8 fn_1_A56C(void)
{
    M725_LINKNODE *node;
    M725_PILOT *player;
    s32 soloLeft = 0;
    s32 teamLeft = 0;

    for (node = lbl_1_bss_190.prev; node != &lbl_1_bss_190; node = node->prev) {
        player = (M725_PILOT *)node;
        if (player->side == 0) {
            soloLeft = player->score;
        }
        else {
            teamLeft += player->score;
        }
    }
    if (soloLeft == 0 || teamLeft == 0) {
        return TRUE;
    }
    return FALSE;
}

/* Every player is out (the time is up). */
void fn_1_A608(void)
{
    M725_PILOT *player = (M725_PILOT *)lbl_1_bss_190.prev;
    M725_LINKNODE *head = &lbl_1_bss_190;

    while ((M725_LINKNODE *)player != head) {
        fn_1_A66C(player);
        player = (M725_PILOT *)player->node.prev;
    }
}

/* A player is out: hides the model, stops the sound and the machine, and waits. */
void fn_1_A66C(M725_PILOT *player)
{
    fn_1_28A80(&player->chr, 1);
    fn_1_294A0(&player->chr);
    fn_1_AF34(player, 0, 0);
    player->unk5C = 1;
    M725_PlayerSeStop(player);
    if (player->side == 0) {
        fn_1_13178(player->solo);
    }
    else {
        fn_1_D98C(player->team);
    }
    M725_SETSTATE(player, lbl_1_data_194);
}

/* from m748DLL/game:fn_1_95CC */
void fn_1_A734(HuVecF *pos)
{
    M725_LINKNODE *head = &lbl_1_bss_190;
    M725_RACER *racer = (M725_RACER *)lbl_1_bss_190.prev;
    s32 i;

    for (i = 0; (M725_LINKNODE *)racer != head; i++) {
        pos[i].x = racer->pos.x;
        pos[i].y = racer->pos.y;
        pos[i].z = racer->pos.z;
        racer = (M725_RACER *)racer->node.prev;
    }
}

/* The players cheer or hang their heads; TRUE when nobody won. */
u8 fn_1_A7C4(void)
{
    M725_PILOT *player;
    M725_LINKNODE *head;
    u8 none;
    {
        M725_LINKNODE *f0 = lbl_1_bss_190.prev;
        M725_LINKNODE *f1 = f0;
        player = (M725_PILOT *)f1;
    }
    head = &lbl_1_bss_190;
    none = 1;
    while ((M725_LINKNODE *)player != head) {
        if (player->winner) {
            fn_1_A894(player);
            none = 0;
        }
        else {
            fn_1_A850(player);
        }
        {
            M725_LINKNODE *nx = player->node.prev;
            player = (M725_PILOT *)nx;
        }
    }
    return none;
}

void fn_1_A84C(void)
{
}

void fn_1_A850(M725_PILOT *player)
{
    M725_SETSTATE(player, lbl_1_data_1A0);
}

void fn_1_A894(M725_PILOT *player)
{
    M725_SETSTATE(player, lbl_1_data_1AC);
}

/* The win state: the machine stops and the character cheers. */
void fn_1_A8D8(M725_PILOT *player)
{
    if (player->side == 0) {
        fn_1_1274C(player);
    }
    else {
        fn_1_CC10(player);
    }
    fn_1_AE80(player, 1, 1);
}

/* The lose state. */
void fn_1_A930(M725_PILOT *player)
{
    if (player->side == 0) {
        fn_1_12750(player);
    }
    else {
        fn_1_CC14(player);
    }
    fn_1_AE80(player, 2, 1);
}

/* A player's frame: the state, then the rumble while playing. */
void fn_1_A988(M725_PILOT *player)
{
    M725_CALLPTMF1(player->state, player);
    if (fn_1_27888() == 2) {
        fn_1_ADC8(player);
    }
    player->unk84++;
}

void fn_1_A9E0(M725_PILOT *player)
{
    fn_1_109D4(player);
}

/* Places a player: at the start before the game, on its machine after. */
void fn_1_AA08(M725_PILOT *player)
{
    if (player->unk5C) {
        fn_1_AA50(player);
    }
    else {
        fn_1_ABB4(player);
    }
}

/* Puts a player and its machine at its place for the start. */
void fn_1_AA50(M725_PILOT *player)
{
    s32 n = (player->side != 0) * (player->index + 1);
    HuVecF pos;
    HuVecF rot;

    pos.x = 350.0f * n - 525.0;
    pos.y = 0.0f;
    pos.z = -200.0f;
    if (player->side == 0) {
        fn_1_13278(player->solo, &pos, 0.0f);
        fn_1_14BFC(player->solo, 0);
    }
    else {
        fn_1_DAB4(player->team, &pos, 0.0f);
        fn_1_FBB8(player->team, 0);
    }
    rot = lbl_1_rodata_3C8;
    pos.z += 300.0f;
    fn_1_28BF8(&player->chr, &rot);
    fn_1_28B68(&player->chr, &pos);
}

/* Moves the machine and puts the character on it (hidden once out). */
void fn_1_ABB4(M725_PILOT *player)
{
    HuVecF rot;
    M725_VECPAIR ofs;
    Mtx m;
    HuVecF *o;

    if (player->out) {
        if (player->side == 0) {
            fn_1_1444C(player->solo);
            fn_1_14BFC(player->solo, 0);
        }
        else {
            fn_1_F224(player->team);
            fn_1_FBB8(player->team, 0);
        }
        fn_1_28A80(&player->chr, 1);
    }
    else {
        fn_1_102A8(player, player->side);
        rot = lbl_1_rodata_3E8;
        rot.y = player->yaw;
        if (player->side == 0) {
            fn_1_13278(player->solo, &player->pos, player->yaw);
            fn_1_14BFC(player->solo, player->blink);
        }
        else {
            fn_1_DAB4(player->team, &player->pos, player->yaw);
            fn_1_FBB8(player->team, player->blink);
        }
        PSMTXRotRad(m, 'y', 0.017453292f * player->yaw);
        ofs = lbl_1_rodata_3F4;
        o = &ofs.v[player->side != 0];
        PSMTXMultVec(m, o, &player->chrPos);
        player->chrPos.x += player->pos.x;
        player->chrPos.y += player->pos.y;
        player->chrPos.z += player->pos.z;
        player->chrRot = rot;
        if (player->blink & 1) {
            fn_1_28A48(&player->chr, 1);
        }
        else {
            fn_1_28A80(&player->chr, 1);
        }
    }
    fn_1_28BF8(&player->chr, &player->chrRot);
    fn_1_28B68(&player->chr, &player->chrPos);
}

/* The rumble after a hit or a shot. */
void fn_1_ADC8(M725_PILOT *player)
{
    s32 vib = 0;

    if (player->vibSmall > 0) {
        player->vibSmall--;
        vib = 1;
    }
    if (player->vibBig > 0) {
        player->vibBig--;
        vib = 2;
    }
    if (player->padNo >= 0) {
        if (vib == 1) {
            omVibrate(player->no, 20, 7, 3);
        }
        if (vib == 2) {
            omVibrate(player->no, 20, 20, 0);
        }
    }
}

/* Blends a player's character into one of its motions (looping unless once). */
void fn_1_AE80(M725_PILOT *player, s32 motion, u8 once)
{
    s16 *mot = (s16 *)fn_1_B710(&player->motions, motion);
    s16 motId = *mot;
    if (player->motion != motion) {
        u32 attr;
        fn_1_28A80(&player->chr, HU3D_MOTATTR_PAUSE);
        if (!once) {
            attr = HU3D_MOTATTR_LOOP;
        }
        else {
            attr = HU3D_MOTATTR_NONE;
        }
        CharMotionShiftSet(player->charNo, motId, 0.0f, 8.0f, attr);
        player->motion = motion;
    }
}

/* Sets a player's character to one of its motions at once. */
void fn_1_AF34(M725_PILOT *player, s32 motion, s32 unused)
{
    s16 *mot = (s16 *)fn_1_B710(&player->motions, motion);
    s16 motId = *mot;
    if (player->motion != motion) {
        fn_1_28A80(&player->chr, HU3D_MOTATTR_PAUSE);
        CharMotionSet(player->charNo, motId);
        player->motion = motion;
    }
}

/* Before the start: the machine rises into place; at the start the player takes the lean
   motion and starts to play. */
void fn_1_AFBC(M725_PILOT *player)
{
    s16 mot;

    if (fn_1_27888() == 2) {
        M725_SETSTATE(player, lbl_1_data_1B8);
        mot = *(s16 *)fn_1_B710(&player->motions, 5);
        if (player->motion != 5) {
            fn_1_28A80(&player->chr, 0x40000002);
            CharMotionSet(player->charNo, mot);
            player->motion = 5;
        }
        player->motMax = CharMotionMaxTimeGet(player->charNo);
        player->motTime = player->motMax * 0.5;
        player->lean = 0.0f;
        CharMotionStartEndSet(player->charNo, player->motTime, player->motTime);
        CharMotionTimeSet(player->charNo, player->motTime);
    }
    else {
        player->pos.y += lbl_1_bss_198;
        if (player->pos.y > 0.0f) {
            player->pos.y = 0.0f;
        }
        if (player->side == 0) {
            fn_1_12748(player);
        }
        else {
            fn_1_CC0C(player);
        }
        mot = *(s16 *)fn_1_B710(&player->motions, 4);
        if (player->motion != 4) {
            fn_1_28A80(&player->chr, 0x40000002);
            CharMotionShiftSet(player->charNo, mot, 0.0f, 8.0f, 0x40000001);
            player->motion = 4;
        }
    }
}

/* Playing: reads the stick, counts down the timers, steers and leans. */
void fn_1_B1A4(M725_PILOT *player)
{
    HuVecF dir;
    u8 fire = fn_1_104B8(player, &dir);

    if (--player->reload < 0) {
        player->reload = 0;
    }
    if (--player->blink < 0) {
        player->blink = 0;
    }
    if (--player->recoil < 0) {
        player->recoil = 0;
        if (player->side == 0) {
            fn_1_12858(player, &dir);
            if (fire) {
                fn_1_12754(player);
            }
        }
        else {
            fn_1_CD38(player, &dir);
            if (fire) {
                fn_1_CC18(player);
            }
        }
    }
    player->unk48 = fn_1_102A8(player, player->side);
    player->motTime = player->lean / 5.0f;
    if (player->motTime < -0.5f) {
        player->motTime = -0.5f;
    }
    if (player->motTime > 0.5f) {
        player->motTime = 0.5f;
    }
    player->motTime = (0.5 + player->motTime) * player->motMax;
    CharMotionStartEndSet(player->charNo, player->motTime, player->motTime);
    CharMotionTimeSet(player->charNo, player->motTime);
}

/* Out: the character is thrown up into the sky, then gone. */
void fn_1_B34C(M725_PILOT *player)
{
    s16 *mot;
    s16 motId;

    player->chrPos.y += 5000.0f / fn_1_111C(1.5f);
    if (player->chrPos.y > 5000.0f) {
        M725_SETSTATE(player, lbl_1_data_1C4);
    }
    mot = (s16 *)fn_1_B710(&player->motions, 3);
    motId = *mot;
    if (player->motion != 3) {
        fn_1_28A80(&player->chr, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(player->charNo, motId, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        player->motion = 3;
    }
}

/* Gone: the character stays hidden. */
void fn_1_B468(M725_PILOT *player)
{
    fn_1_28A48(&player->chr, 1);
}

/* from m735DLL/game:fn_1_E7B0 */
M725_LISTENER **fn_1_B498(M725_LISTENER **ptr, s16 del)
{
    M725_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M725_LISTENER *(*)(M725_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_1BA10(ptr);
        }
    }
    return ptr;
}

/* from m735DLL/game:fn_1_6420 */
M725_VECTOR *fn_1_B514(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_64B4 */
M725_VECTOR *fn_1_B5A8(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_7514 */
M725_VECTOR *fn_1_B634(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M725_VecData(vec)) {
            M725_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_B6B8(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* vector<s16>::at */
s16 *fn_1_B710(M725_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M725_STDERR, lbl_1_data_1D0);
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

/* from m735DLL/game:fn_1_E928 */
void fn_1_B788(M725_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M725_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

/* from m756DLL/game:fn_1_3D00 */
void fn_1_BB38(M725_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        void *old;
        s16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M725_STDERR, lbl_1_data_225);
            fn_800F6464();
        }
        old = vec->data;
        data = fn_1_1B910(num * sizeof(s16));
        if (data == NULL) {
            fprintf(M725_STDERR, lbl_1_data_20B);
            fn_800F6464();
        }
        vec->data = data;
        if (old) {
            memcpy(vec->data, old, ((s16 *)old + vec->size - (s16 *)old) * sizeof(s16));
            fn_1_1BA10(old);
        }
        vec->cap = num;
    }
}

/* from m756DLL/game:fn_1_BBD0, plus the speed */
void fn_1_BC60(void)
{
    M725_LINKNODE *head = &lbl_1_bss_190;
    lbl_1_bss_178 = fn_1_23F8(2);
    lbl_1_bss_17C = 210;
    lbl_1_bss_180 = 210;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_BD04, &lbl_1_bss_184);
    lbl_1_bss_198 = 8.333333f;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_BD04(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* from m756DLL/game:fn_1_175C */
void fn_1_BD5C(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_BDBC(f, end, func);
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_BDBC(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* A team player starts with three lives and a first plan. */
void fn_1_BE1C(M725_PILOT *player)
{
    player->score = 3;
    fn_1_BE54(player);
}

void fn_1_BE54(M725_PILOT *player)
{
    M725_TeamPlan(player);
}

/* Where the one player is, while it is still in. */
u8 fn_1_C004(M725_PILOT *self, HuVecF *pos)
{
    M725_PILOT *player = (M725_PILOT *)fn_1_981C();
    M725_LINKNODE *head = fn_1_9840();

    while ((M725_LINKNODE *)player != head) {
        if (player->side == 0 && !player->out) {
            *pos = player->pos;
            return TRUE;
        }
        player = (M725_PILOT *)player->node.prev;
    }
    return FALSE;
}

/* A team computer's stick and button: it drives by its plan and fires now and then, more
   carefully the better it is. */
u8 fn_1_C0A4(M725_PILOT *player, HuVecF *dir)
{
    u8 fire = FALSE;
    M725_PILOT *other;
    M725_LINKNODE *head;
    HuVecF *p;
    HuVecF target;
    u8 shoot;

    if (--player->comTimer < 0) {
        M725_TeamPlan(player);
    }
    other = (M725_PILOT *)fn_1_981C();
    head = fn_1_9840();
    while ((M725_LINKNODE *)other != head) {
        if (other->side == 0 && !other->out) {
            p = &other->pos;
            target.x = p->x;
            target.y = p->y;
            target.z = p->z;
            break;
        }
        other = (M725_PILOT *)other->node.prev;
    }
    shoot = FALSE;
    if (player->comDif == 0) {
        shoot = (fn_1_2B16C() & 0x3F) == 0;
    }
    else {
        shoot = (fn_1_2B16C() & 0xF) == 0;
    }
    switch (player->comMode) {
        case 0:
        case 1:
            if (shoot) {
                if (player->comDif > 2) {
                    if (fn_1_FEA0(player, &target)) {
                        fire = TRUE;
                        M725_TeamPlan(player);
                    }
                }
                else {
                    fire = TRUE;
                    M725_TeamPlan(player);
                }
            }
            break;
        case 2:
            player->comTarget.x = target.x;
            player->comTarget.y = target.y;
            player->comTarget.z = target.z;
            if (shoot && fn_1_FEA0(player, &target)) {
                fire = TRUE;
                M725_TeamPlan(player);
            }
            break;
        case 3:
            player->comTarget.x = target.x;
            player->comTarget.y = target.y;
            player->comTarget.z = target.z;
            if (shoot && fn_1_FEA0(player, &target)) {
                fire = TRUE;
                M725_TeamPlan(player);
            }
            break;
    }
    if (fn_1_FD54(player, dir) && player->comDif == 3) {
        M725_TeamPlan(player);
    }
    if (fn_1_FFE0(player, &target) && player->comMode > 0) {
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
    }
    PSVECScale(dir, dir, lbl_1_rodata_484[player->comDif]);
    return fire;
}

void fn_1_CC0C(M725_PILOT *player)
{
}

void fn_1_CC10(M725_PILOT *player)
{
}

void fn_1_CC14(M725_PILOT *player)
{
}

/* A team player fires: a shot from the front of its machine, unless it is still reloading. */
void fn_1_CC18(M725_PILOT *player)
{
    Mtx rot;
    HuVecF pos;
    M725_GUNS *guns;
    M725_EFFECT *eff;

    if (player->reload == 0) {
        player->recoil = fn_1_247C(0.25);
        player->reload = fn_1_247C(0.5);
        PSMTXRotRad(rot, 'y', 0.017453292f * player->yaw);
        PSMTXMultVec(rot, &lbl_1_rodata_498, &pos);
        PSVECAdd(&player->pos, &pos, &pos);
        guns = lbl_1_bss_44;
        fn_1_27C8(guns, &pos, player->yaw, player->no);
        fn_1_DA48(player->team);
        eff = fn_1_1B910(sizeof(M725_EFFECT));
        if (eff) {
            eff = fn_1_4160(eff, &pos);
        }
    }
}

/* A team player steers: turns toward the stick and drives along its heading; the wheels turn
   with it. */
void fn_1_CD38(M725_PILOT *player, HuVecF *dir)
{
    float turn;
    float yaw;
    float c;
    float s;
    HuVecF fwd;
    HuVecF move;
    float dot;
    float speed;
    float left;
    float right;

    player->speed = PSVECMag(dir);
    if (player->unk48) {
        player->speed *= 0.5f;
    }
    if (player->speed < 0.01f) {
        fn_1_9AC0(player);
    }
    else {
        fn_1_9A28(player);
        player->yawTarget = 180.0 * (atan2(dir->x, dir->z) / 3.141592653589793);
        turn = fn_1_14AC(player->yawTarget, player->yaw, 5.0f);
        player->yaw += turn;
        player->lean += (turn - player->lean) / fn_1_111C(0.1f);
        yaw = 3.141592653589793 * player->yaw / 180.0;
        c = cos(yaw);
        s = sin(yaw);
        fwd.x = s;
        fwd.y = 0.0f;
        fwd.z = c;
        dot = PSVECDotProduct(&fwd, dir);
        speed = 15.0f * (1.6666666666666667 * dot);
        PSVECScale(&fwd, &move, speed * player->speed);
        PSVECAdd(&move, &player->pos, &player->pos);
        left = speed * player->speed / 408.2;
        right = speed * player->speed / 408.2;
        turn = 400.0f * (turn / fn_1_111C(1.0f));
        fn_1_D4C4(player->team, left, right, turn * dot);
    }
}

/* A team player's machine: its body in the player's colour and six parts. */
M725_TEAMGEAR *fn_1_CFF4(M725_TEAMGEAR *gear, s32 no)
{
    gear->active = 0;
    gear->hidden = 0;
    fn_1_2859C(&gear->models[0], lbl_1_rodata_4EC[no]);
    fn_1_2859C(&gear->models[1], 0x67000E);
    fn_1_2859C(&gear->models[2], 0x67000F);
    fn_1_2859C(&gear->models[3], 0x670010);
    fn_1_2859C(&gear->models[4], 0x670011);
    fn_1_2859C(&gear->models[5], 0x670012);
    fn_1_2859C(&gear->models[6], 0x670013);
    gear->steer = 0.0f;
    fn_1_28DDC(&gear->models[0], 2);
    fn_1_28E14(&gear->models[0], 1);
    fn_1_294A0(&gear->models[0]);
    fn_1_28DDC(&gear->models[1], 2);
    fn_1_28E14(&gear->models[1], 1);
    fn_1_294A0(&gear->models[1]);
    fn_1_28DDC(&gear->models[2], 2);
    fn_1_28E14(&gear->models[2], 1);
    fn_1_294A0(&gear->models[2]);
    fn_1_28DDC(&gear->models[3], 2);
    fn_1_28E14(&gear->models[3], 1);
    fn_1_294A0(&gear->models[3]);
    fn_1_28DDC(&gear->models[4], 2);
    fn_1_28E14(&gear->models[4], 1);
    fn_1_294A0(&gear->models[4]);
    fn_1_28DDC(&gear->models[5], 2);
    fn_1_28E14(&gear->models[5], 1);
    fn_1_294A0(&gear->models[5]);
    fn_1_28DDC(&gear->models[6], 2);
    fn_1_28E14(&gear->models[6], 1);
    fn_1_294A0(&gear->models[6]);
    gear->pos[0].x = 0.0f;
    gear->pos[0].y = 0.0f;
    gear->pos[0].z = 0.0f;
    gear->pos[1].x = 0.0f;
    gear->pos[1].y = 0.0f;
    gear->pos[1].z = 0.0f;
    gear->pos[2].x = 0.0f;
    gear->pos[2].y = 0.0f;
    gear->pos[2].z = 0.0f;
    gear->pos[3].x = 0.0f;
    gear->pos[3].y = 0.0f;
    gear->pos[3].z = 0.0f;
    gear->pos[4].x = 0.0f;
    gear->pos[4].y = 0.0f;
    gear->pos[4].z = 0.0f;
    gear->pos[5].x = 0.0f;
    gear->pos[5].y = 0.0f;
    gear->pos[5].z = 0.0f;
    gear->pos[6].x = 0.0f;
    gear->pos[6].y = 0.0f;
    gear->pos[6].z = 0.0f;
    gear->rot[0].x = 0.0f;
    gear->rot[0].y = 0.0f;
    gear->rot[0].z = 0.0f;
    gear->rot[1].x = 0.0f;
    gear->rot[1].y = 0.0f;
    gear->rot[1].z = 0.0f;
    gear->rot[2].x = 0.0f;
    gear->rot[2].y = 0.0f;
    gear->rot[2].z = 0.0f;
    gear->rot[3].x = 0.0f;
    gear->rot[3].y = 0.0f;
    gear->rot[3].z = 0.0f;
    gear->rot[4].x = 0.0f;
    gear->rot[4].y = 0.0f;
    gear->rot[4].z = 0.0f;
    gear->rot[5].x = 0.0f;
    gear->rot[5].y = 0.0f;
    gear->rot[5].z = 0.0f;
    gear->rot[6].x = 0.0f;
    gear->rot[6].y = 0.0f;
    gear->rot[6].z = 0.0f;
    return gear;
}

void fn_1_D444(float *ang, float turns)
{
    M725_Spin(ang, turns);
}

/* Turns the team machine's wheels (left ones by left, right ones by right) and eases the
   steering toward steer. */
void fn_1_D4C4(M725_TEAMGEAR *gear, float left, float right, float steer)
{
    M725_Spin(&gear->rot[1].x, 1.7333333333333334 * left);
    M725_Spin(&gear->rot[2].x, 1.7333333333333334 * right);
    M725_Spin(&gear->rot[3].x, 1.7333333333333334 * left);
    M725_Spin(&gear->rot[4].x, 1.7333333333333334 * right);
    M725_Spin(&gear->rot[5].x, 1.7333333333333334 * left);
    M725_Spin(&gear->rot[6].x, 1.7333333333333334 * right);
    gear->steer += (steer - gear->steer) / fn_1_247C(0.2);
}

/* Hides the team machine. */
void fn_1_D908(M725_TEAMGEAR *gear)
{
    gear->hidden = TRUE;
    fn_1_28A48(&gear->models[0], 1);
    fn_1_28A48(&gear->models[1], 1);
    fn_1_28A48(&gear->models[2], 1);
    fn_1_28A48(&gear->models[3], 1);
    fn_1_28A48(&gear->models[4], 1);
    fn_1_28A48(&gear->models[5], 1);
    fn_1_28A48(&gear->models[6], 1);
}

/* Shows the team machine again and stops its motions. */
void fn_1_D98C(M725_TEAMGEAR *gear)
{
    gear->hidden = FALSE;
    fn_1_28A80(&gear->models[0], 1);
    fn_1_28A80(&gear->models[1], 1);
    fn_1_28A80(&gear->models[2], 1);
    fn_1_28A80(&gear->models[3], 1);
    fn_1_28A80(&gear->models[4], 1);
    fn_1_28A80(&gear->models[5], 1);
    fn_1_28A80(&gear->models[6], 1);
    fn_1_294A0(&gear->models[0]);
    fn_1_294A0(&gear->models[1]);
    fn_1_294A0(&gear->models[2]);
    fn_1_294A0(&gear->models[3]);
    fn_1_294A0(&gear->models[4]);
    fn_1_294A0(&gear->models[5]);
    fn_1_294A0(&gear->models[6]);
}

/* Plays the team machine's firing motion from the start. */
void fn_1_DA48(M725_TEAMGEAR *gear)
{
    fn_1_28A80(&gear->models[0], HU3D_MOTATTR_LOOP);
    fn_1_28A80(&gear->models[0], 0x40000040);
    fn_1_28A80(&gear->models[0], 0x40000002);
    fn_1_298FC(&gear->models[0], 0.0f);
}

/* Puts the team machine at pos facing yaw: the body, and the wheels round it (spread while
   the machine is boosted, which also throws up dust and tilts the wheels). */
void fn_1_DAB4(M725_TEAMGEAR *gear, HuVecF *pos, float yaw)
{
    M725_WHEELOFS ofs = lbl_1_rodata_508;
    Mtx rot;
    M725_EFFECT *eff;

    PSMTXRotRad(rot, 'y', 0.017453292f * yaw);
    gear->pos[0].x = pos->x;
    gear->pos[0].y = pos->y;
    gear->pos[0].z = pos->z;
    PSMTXMultVec(rot, &ofs.v[gear->active == 1][0], &gear->pos[1]);
    PSMTXMultVec(rot, &ofs.v[gear->active == 1][1], &gear->pos[2]);
    PSMTXMultVec(rot, &ofs.v[gear->active == 1][2], &gear->pos[3]);
    PSMTXMultVec(rot, &ofs.v[gear->active == 1][3], &gear->pos[4]);
    PSMTXMultVec(rot, &ofs.v[gear->active == 1][4], &gear->pos[5]);
    PSMTXMultVec(rot, &ofs.v[gear->active == 1][5], &gear->pos[6]);
    PSVECAdd(&gear->pos[0], &gear->pos[1], &gear->pos[1]);
    PSVECAdd(&gear->pos[0], &gear->pos[2], &gear->pos[2]);
    PSVECAdd(&gear->pos[0], &gear->pos[3], &gear->pos[3]);
    PSVECAdd(&gear->pos[0], &gear->pos[4], &gear->pos[4]);
    PSVECAdd(&gear->pos[0], &gear->pos[5], &gear->pos[5]);
    PSVECAdd(&gear->pos[0], &gear->pos[6], &gear->pos[6]);
    gear->rot[0].x = 0.0f;
    gear->rot[0].y = 0.0f;
    gear->rot[0].z = 0.0f;
    gear->rot[1].x = 0.0f;
    gear->rot[1].y = 0.0f;
    gear->rot[1].z = 0.0f;
    gear->rot[2].x = 0.0f;
    gear->rot[2].y = 0.0f;
    gear->rot[2].z = 0.0f;
    gear->rot[3].x = 0.0f;
    gear->rot[3].y = 0.0f;
    gear->rot[3].z = 0.0f;
    gear->rot[4].x = 0.0f;
    gear->rot[4].y = 0.0f;
    gear->rot[4].z = 0.0f;
    gear->rot[5].x = 0.0f;
    gear->rot[5].y = 0.0f;
    gear->rot[5].z = 0.0f;
    gear->rot[6].x = 0.0f;
    gear->rot[6].y = 0.0f;
    gear->rot[6].z = 0.0f;
    gear->rot[6].y = yaw;
    gear->rot[5].y = yaw;
    gear->rot[0].y = yaw;
    gear->rot[1].y = gear->steer + yaw;
    gear->rot[2].y = gear->steer + yaw;
    gear->rot[3].y = gear->steer + yaw;
    gear->rot[4].y = gear->steer + yaw;
    if (gear->active) {
        if ((fn_1_2B16C() & 0xF) == 0) {
            eff = fn_1_1B910(sizeof(M725_EFFECT));
            if (eff) {
                eff = fn_1_62E0(eff, &gear->pos[0]);
            }
        }
        gear->rot[0].z = 10.0f;
        gear->rot[5].z = 15.0f;
        gear->rot[3].z = 15.0f;
        gear->rot[1].z = 15.0f;
        gear->rot[6].z = -15.0f;
        gear->rot[4].z = -15.0f;
        gear->rot[2].z = -15.0f;
    }
}

void fn_1_DF44(HuVecF *piece, HuVecF *mid, HuVecF *vel, HuVecF *spin)
{
    M725_PieceFly(piece, mid, vel, spin);
}

/* The team machine is destroyed: its motions stop and every piece flies off. */
void fn_1_E198(M725_TEAMGEAR *gear)
{
    fn_1_29598(&gear->models[0]);
    fn_1_29598(&gear->models[1]);
    fn_1_29598(&gear->models[2]);
    fn_1_29598(&gear->models[3]);
    fn_1_29598(&gear->models[4]);
    fn_1_29598(&gear->models[5]);
    fn_1_29598(&gear->models[6]);
    M725_PieceFly(&gear->pos[0], &gear->pos[0], &gear->vel[0], &gear->spin[0]);
    M725_PieceFly(&gear->pos[1], &gear->pos[0], &gear->vel[1], &gear->spin[1]);
    M725_PieceFly(&gear->pos[2], &gear->pos[0], &gear->vel[2], &gear->spin[2]);
    M725_PieceFly(&gear->pos[3], &gear->pos[0], &gear->vel[3], &gear->spin[3]);
    M725_PieceFly(&gear->pos[4], &gear->pos[0], &gear->vel[4], &gear->spin[4]);
    M725_PieceFly(&gear->pos[5], &gear->pos[0], &gear->vel[5], &gear->spin[5]);
    M725_PieceFly(&gear->pos[6], &gear->pos[0], &gear->vel[6], &gear->spin[6]);
    printf(lbl_1_data_348, gear->vel[0].x, gear->vel[0].y, gear->vel[0].z);
}

void fn_1_F0C8(HuVecF *ang, HuVecF *spin)
{
    M725_AngAdd(ang, spin);
}

/* The team machine's wreck: the pieces fly and spin, trailing smoke, until they are up out of
   sight; then the machine is hidden. */
void fn_1_F224(M725_TEAMGEAR *gear)
{
    M725_EFFECT *eff;

    if (gear->pos[0].y > 5000.0f) {
        gear->active = 1;
        gear->hidden = 1;
        fn_1_28A48(&gear->models[0], 1);
        fn_1_28A48(&gear->models[1], 1);
        fn_1_28A48(&gear->models[2], 1);
        fn_1_28A48(&gear->models[3], 1);
        fn_1_28A48(&gear->models[4], 1);
        fn_1_28A48(&gear->models[5], 1);
        fn_1_28A48(&gear->models[6], 1);
    }
    else {
        PSVECAdd(&gear->pos[0], &gear->vel[0], &gear->pos[0]);
        PSVECAdd(&gear->pos[1], &gear->vel[1], &gear->pos[1]);
        PSVECAdd(&gear->pos[2], &gear->vel[2], &gear->pos[2]);
        PSVECAdd(&gear->pos[3], &gear->vel[3], &gear->pos[3]);
        PSVECAdd(&gear->pos[4], &gear->vel[4], &gear->pos[4]);
        PSVECAdd(&gear->pos[5], &gear->vel[5], &gear->pos[5]);
        PSVECAdd(&gear->pos[6], &gear->vel[6], &gear->pos[6]);
        M725_AngAdd(&gear->rot[0], &gear->spin[0]);
        M725_AngAdd(&gear->rot[1], &gear->spin[1]);
        M725_AngAdd(&gear->rot[2], &gear->spin[2]);
        M725_AngAdd(&gear->rot[3], &gear->spin[3]);
        M725_AngAdd(&gear->rot[4], &gear->spin[4]);
        M725_AngAdd(&gear->rot[5], &gear->spin[5]);
        M725_AngAdd(&gear->rot[6], &gear->spin[6]);
        eff = fn_1_1B910(sizeof(M725_EFFECT));
        if (eff) {
            eff = fn_1_5B80(eff, &gear->pos[0]);
        }
    }
}

/* Draws the team machine (hidden, or flashing after a hit). */
void fn_1_FBB8(M725_TEAMGEAR *gear, s32 blink)
{
    if ((blink & 1) || gear->hidden) {
        fn_1_28A48(&gear->models[0], 1);
        fn_1_28A48(&gear->models[1], 1);
        fn_1_28A48(&gear->models[2], 1);
        fn_1_28A48(&gear->models[3], 1);
        fn_1_28A48(&gear->models[4], 1);
        fn_1_28A48(&gear->models[5], 1);
        fn_1_28A48(&gear->models[6], 1);
    }
    else {
        fn_1_28A80(&gear->models[0], 1);
        fn_1_28A80(&gear->models[1], 1);
        fn_1_28A80(&gear->models[2], 1);
        fn_1_28A80(&gear->models[3], 1);
        fn_1_28A80(&gear->models[4], 1);
        fn_1_28A80(&gear->models[5], 1);
        fn_1_28A80(&gear->models[6], 1);
    }
    fn_1_28BF8(&gear->models[0], &gear->rot[0]);
    fn_1_28B68(&gear->models[0], &gear->pos[0]);
    fn_1_28BF8(&gear->models[1], &gear->rot[1]);
    fn_1_28B68(&gear->models[1], &gear->pos[1]);
    fn_1_28BF8(&gear->models[2], &gear->rot[2]);
    fn_1_28B68(&gear->models[2], &gear->pos[2]);
    fn_1_28BF8(&gear->models[3], &gear->rot[3]);
    fn_1_28B68(&gear->models[3], &gear->pos[3]);
    fn_1_28BF8(&gear->models[4], &gear->rot[4]);
    fn_1_28B68(&gear->models[4], &gear->pos[4]);
    fn_1_28BF8(&gear->models[5], &gear->rot[5]);
    fn_1_28B68(&gear->models[5], &gear->pos[5]);
    fn_1_28BF8(&gear->models[6], &gear->rot[6]);
    fn_1_28B68(&gear->models[6], &gear->pos[6]);
}

/* A team computer's stick toward its target; TRUE once it is there. */
u8 fn_1_FD54(M725_PILOT *player, HuVecF *dir)
{
    dir->x = player->comTarget.x - player->pos.x;
    dir->z = player->comTarget.z - player->pos.z;
    dir->y = 0.0f;
    if (fabs(dir->x) < 25.0 && fabs(dir->z) < 25.0) {
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
        return TRUE;
    }
    PSVECNormalize(dir, dir);
    return FALSE;
}

/* TRUE when the player faces roughly toward pos. */
u8 fn_1_FEA0(M725_PILOT *player, HuVecF *pos)
{
    float yaw = 3.141592653589793 * player->yaw / 180.0;
    float c = cos(yaw);
    float s = sin(yaw);
    HuVecF fwd;
    HuVecF to;
    float dot;

    fwd.x = s;
    fwd.y = 0.0f;
    fwd.z = c;
    to.x = pos->x - player->pos.x;
    to.z = pos->z - player->pos.z;
    to.y = 0.0f;
    PSVECNormalize(&to, &to);
    dot = PSVECDotProduct(&fwd, &to);
    if (dot < 0.75f) {
        return FALSE;
    }
    return TRUE;
}

/* TRUE when the player faces straight toward pos. */
u8 fn_1_FFE0(M725_PILOT *player, HuVecF *pos)
{
    float yaw = 3.141592653589793 * player->yaw / 180.0;
    float c = cos(yaw);
    float s = sin(yaw);
    HuVecF fwd;
    HuVecF to;
    float dot;

    fwd.x = s;
    fwd.y = 0.0f;
    fwd.z = c;
    to.x = pos->x - player->pos.x;
    to.z = pos->z - player->pos.z;
    to.y = 0.0f;
    PSVECNormalize(&to, &to);
    dot = PSVECDotProduct(&fwd, &to);
    if (dot < 0.99f) {
        return FALSE;
    }
    return TRUE;
}

void fn_1_10120(M725_PILOT *player)
{
    M725_PilotHit(player);
}

/* Keeps a player inside the ring (1250 alone, 1320 for the team); TRUE when it was pushed back. */
u8 fn_1_102A8(M725_PILOT *player, s32 side)
{
    double limit = 1320.0;
    float x;
    float z;
    float d2;
    float d;

    if (side == 0) {
        limit = 1250.0;
    }
    x = player->pos.x;
    z = player->pos.z;
    d2 = x * x + z * z;
    if (d2 > limit * limit) {
        d = M725_Sqrt(d2);
        player->pos.x = limit * x / d;
        player->pos.z = limit * z / d;
        return TRUE;
    }
    return FALSE;
}

/* Reads a player's stick into dir (x and z on the ground); TRUE on the A button. A computer
   player decides with its machine's own code. */
u8 fn_1_104B8(M725_PILOT *player, HuVecF *dir)
{
    u8 fire;
    float x;
    float y;

    dir->x = 0.0f;
    dir->y = 0.0f;
    dir->z = 0.0f;
    fire = FALSE;
    if (fn_1_27888() == 2) {
        x = 0.0f;
        y = 0.0f;
        if (player->padNo < 0) {
            if (player->side == 0) {
                fire = fn_1_11B6C(player, dir);
            }
            else {
                fire = fn_1_C0A4(player, dir);
            }
        }
        else {
            x = HuPadStkXf[player->padNo];
            y = HuPadStkYf[player->padNo];
            dir->x = x;
            dir->y = 0.0f;
            dir->z = -y;
            if (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
                fire = TRUE;
            }
        }
    }
    return fire;
}

BOOL fn_1_10634(M725_PILOT *player, HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB, float dist)
{
    return M725_PilotPush(a, b, pushA, pushB, dist);
}

/* Keeps a player off the others (the one player is pushed less) and off the field. */
void fn_1_109D4(M725_PILOT *player)
{
    M725_PILOT *other;
    M725_LINKNODE *head;
    u8 hit;
    double dist;
    HuVecF pushA;
    HuVecF pushB;
    HuVecF pts[3];
    Mtx rot;
    s32 i;
    float radius;

    if (!player->out) {
        other = (M725_PILOT *)fn_1_981C();
        head = fn_1_9840();
        while ((M725_LINKNODE *)other != head) {
            if (player != other && !other->out) {
                dist = 170.0;
                if (player->side == 0 || other->side == 0) {
                    dist += 220.00000000000003;
                }
                else {
                    dist *= 2.0;
                }
                hit = M725_PilotPush(&player->pos, &other->pos, &pushA, &pushB, dist);
                if (player->side == 0) {
                    PSVECScale(&pushA, &pushA, 0.2f);
                    PSVECScale(&pushB, &pushB, 1.8f);
                }
                else if (other->side == 0) {
                    PSVECScale(&pushA, &pushA, 1.8f);
                    PSVECScale(&pushB, &pushB, 0.2f);
                }
                player->pos.x += pushA.x;
                player->pos.z += pushA.z;
                other->pos.x += pushB.x;
                other->pos.z += pushB.z;
            }
            other = (M725_PILOT *)other->node.prev;
        }
        PSMTXRotRad(rot, 'y', 0.017453292f * player->yaw);
        for (i = 0; i < 3; i++) {
            PSMTXMultVec(rot, &lbl_1_rodata_638[player->side != 0][i], &pts[i]);
        }
        if (player->side == 0) {
            radius = 165.0f;
        }
        else {
            radius = 116.0f;
        }
        fn_1_16B88(&player->pos, pts, radius);
    }
}

/* A shot at pos from owner: TRUE when it hits a player still in. The one player loses a
   life (unless it is still flashing); a team player only stops the shot. */
u8 fn_1_10F80(HuVecF *pos, s32 owner)
{
    M725_PILOT *player = (M725_PILOT *)fn_1_981C();
    M725_LINKNODE *head = fn_1_9840();
    u8 hit = FALSE;
    float dx;
    float dz;
    float dist;
    M725_EFFECT *eff;

    while ((M725_LINKNODE *)player != head) {
        if (!player->dead) {
            dx = player->pos.x - pos->x;
            dz = player->pos.z - pos->z;
            dist = M725_Sqrt(dx * dx + dz * dz);
            if (player->side == 0) {
                if (dist < 155.0) {
                    hit = TRUE;
                    if (!player->blink) {
                        eff = fn_1_1B910(sizeof(M725_EFFECT));
                        if (eff) {
                            eff = fn_1_4770(eff, pos);
                        }
                        M725_PilotHit(player);
                    }
                }
            }
            else if (owner != player->no && dist < 116.0) {
                hit = TRUE;
            }
        }
        player = (M725_PILOT *)player->node.prev;
    }
    return hit;
}

/* The one player's shot at pos: TRUE when it hits a team player still in, who loses a life
   (unless still flashing). */
u8 fn_1_113C0(HuVecF *pos)
{
    M725_PILOT *player = (M725_PILOT *)fn_1_981C();
    M725_LINKNODE *head = fn_1_9840();
    u8 hit = FALSE;
    float dx;
    float dz;
    float dist;
    M725_EFFECT *eff;

    while ((M725_LINKNODE *)player != head) {
        if (!player->dead && player->side != 0) {
            dx = player->pos.x - pos->x;
            dz = player->pos.z - pos->z;
            dist = M725_Sqrt(dx * dx + dz * dz);
            if (dist < 116.0) {
                hit = TRUE;
                if (!player->blink) {
                    eff = fn_1_1B910(sizeof(M725_EFFECT));
                    if (eff) {
                        eff = fn_1_4770(eff, pos);
                    }
                    M725_PilotHit(player);
                }
            }
        }
        player = (M725_PILOT *)player->node.prev;
    }
    return hit;
}

/* from m741DLL/game:fn_1_9154 */
void fn_1_117D0(void)
{
    lbl_1_bss_1A0 = fn_1_23F8(2);
    lbl_1_bss_1A4 = 210;
    lbl_1_bss_1A8 = 210;
}

/* The one player starts with ten lives. */
void fn_1_11820(M725_PILOT *player)
{
    player->score = 10;
}

void fn_1_1182C(M725_PILOT *player)
{
    M725_SoloPlan(player);
}

/* The team player most in front of the one player (still in); TRUE when there is one. */
u8 fn_1_119C4(M725_PILOT *player, HuVecF *pos)
{
    M725_PILOT *other = (M725_PILOT *)fn_1_981C();
    M725_LINKNODE *head = fn_1_9840();
    u8 found = FALSE;
    float best = -1.0f;
    float yaw;
    float c;
    float s;
    HuVecF fwd;
    HuVecF to;
    float dot;

    while ((M725_LINKNODE *)other != head) {
        if (other->side != 0 && !other->out) {
            yaw = 3.141592653589793 * player->yaw / 180.0;
            c = cos(yaw);
            s = sin(yaw);
            fwd.x = s;
            fwd.y = 0.0f;
            fwd.z = c;
            to.x = other->pos.x - player->pos.x;
            to.z = other->pos.z - player->pos.z;
            to.y = 0.0f;
            PSVECNormalize(&to, &to);
            dot = PSVECDotProduct(&fwd, &to);
            if (dot > best) {
                best = dot;
                pos->x = other->pos.x;
                pos->y = other->pos.y;
                pos->z = other->pos.z;
                found = TRUE;
            }
        }
        other = (M725_PILOT *)other->node.prev;
    }
    return found;
}

/* The one computer player's stick and button: it drives by its plan, goes after the team
   player most in front of it and fires when it faces it, more often the better it is; in
   plan 4 it circles its target. */
u8 fn_1_11B6C(M725_PILOT *player, HuVecF *dir)
{
    u8 fire = FALSE;
    M725_PILOT *other;
    M725_LINKNODE *head;
    u8 found;
    float best;
    float yaw;
    float c;
    float s;
    HuVecF fwd;
    HuVecF to;
    float dot;
    HuVecF *p;
    HuVecF target;
    u8 drive;
    u8 shoot;
    u8 there;
    float ang;
    Mtx rot;

    if (--player->comTimer < 0) {
        M725_SoloPlan(player);
    }
    other = (M725_PILOT *)fn_1_981C();
    head = fn_1_9840();
    best = -1.0f;
    found = FALSE;
    while ((M725_LINKNODE *)other != head) {
        if (other->side != 0 && !other->out) {
            yaw = 3.141592653589793 * player->yaw / 180.0;
            c = cos(yaw);
            s = sin(yaw);
            fwd.x = s;
            fwd.y = 0.0f;
            fwd.z = c;
            to.x = other->pos.x - player->pos.x;
            to.z = other->pos.z - player->pos.z;
            to.y = 0.0f;
            PSVECNormalize(&to, &to);
            dot = PSVECDotProduct(&fwd, &to);
            if (dot > best) {
                best = dot;
                p = &other->pos;
                target.x = p->x;
                target.y = p->y;
                target.z = p->z;
                found = TRUE;
            }
        }
        other = (M725_PILOT *)other->node.prev;
    }
    drive = TRUE;
    shoot = FALSE;
    if (player->comDif == 0) {
        shoot = (fn_1_2B16C() & 0x1F) == 0;
    }
    else {
        shoot = (fn_1_2B16C() & 0x7) == 0;
    }
    switch (player->comMode) {
        case 0:
            break;
        case 1:
            if (shoot) {
                if (player->comDif > 2) {
                    if (fn_1_FEA0(player, &target)) {
                        fire = TRUE;
                        M725_SoloPlan(player);
                    }
                }
                else {
                    fire = TRUE;
                    M725_SoloPlan(player);
                }
            }
            break;
        case 2:
            player->comTarget.x = target.x;
            player->comTarget.y = target.y;
            player->comTarget.z = target.z;
            if (shoot && fn_1_FEA0(player, &target)) {
                fire = TRUE;
                M725_SoloPlan(player);
            }
            break;
        case 3:
            player->comTarget.x = target.x;
            player->comTarget.y = target.y;
            player->comTarget.z = target.z;
            if (shoot && fn_1_FEA0(player, &target)) {
                fire = TRUE;
            }
            break;
        case 4:
            player->comTarget.x = target.x;
            player->comTarget.y = target.y;
            player->comTarget.z = target.z;
            if (shoot && fn_1_FEA0(player, &target)) {
                fire = TRUE;
            }
            if (!fn_1_FFE0(player, &target)) {
                there = fn_1_FD54(player, dir);
                ang = 180.0 * (atan2(dir->x, dir->z) / 3.141592653589793);
                ang = fn_1_13F4(ang, player->yaw);
                if (ang < 0.0f) {
                    ang = player->yaw - 120.0f;
                    if (ang < -180.0f) {
                        ang += 360.0f;
                    }
                }
                else {
                    ang = 120.0f + player->yaw;
                    if (ang > 180.0f) {
                        ang -= 360.0f;
                    }
                }
                PSMTXRotRad(rot, 'Y', 0.017453292f * ang);
                PSMTXMultVec(rot, &lbl_1_rodata_71C, dir);
            }
            drive = FALSE;
            break;
    }
    if (drive && fn_1_FD54(player, dir) && player->comDif == 3) {
        M725_SoloPlan(player);
    }
    PSVECScale(dir, dir, lbl_1_rodata_728[player->comDif]);
    return fire;
}

void fn_1_12748(M725_PILOT *player)
{
}

void fn_1_1274C(M725_PILOT *player)
{
}

void fn_1_12750(M725_PILOT *player)
{
}

/* The one player fires, unless it is still reloading. */
void fn_1_12754(M725_PILOT *player)
{
    Mtx rot;
    HuVecF pos;
    M725_GUNS *guns;
    M725_EFFECT *eff;

    if (player->reload == 0) {
        player->recoil = 0;
        player->reload = fn_1_247C(0.3);
        PSMTXRotRad(rot, 'y', 0.017453292f * player->yaw);
        PSMTXMultVec(rot, &lbl_1_rodata_740, &pos);
        PSVECAdd(&player->pos, &pos, &pos);
        guns = lbl_1_bss_44;
        fn_1_2768(guns, &pos, player->yaw);
        fn_1_1320C(player->solo);
        eff = fn_1_1B910(sizeof(M725_EFFECT));
        if (eff) {
            eff = fn_1_4160(eff, &pos);
        }
    }
}

/* The one player steers: turns toward the stick and drives forward only; the tracks turn
   with it. */
void fn_1_12858(M725_PILOT *player, HuVecF *dir)
{
    float turn;
    float yaw;
    float c;
    float s;
    HuVecF fwd;
    HuVecF move;
    float dot;
    float speed;
    float right;
    float left;

    player->speed = PSVECMag(dir);
    if (player->unk48) {
        player->speed *= 0.5f;
    }
    if (player->speed < 0.01f) {
        fn_1_9AC0(player);
        player->lean += -player->lean / fn_1_111C(0.1f);
        return;
    }
    fn_1_9A28(player);
    player->yawTarget = 180.0 * (atan2(dir->x, dir->z) / 3.141592653589793);
    turn = fn_1_14AC(player->yawTarget, player->yaw, 5.0f);
    player->yaw += turn;
    player->lean += (turn - player->lean) / fn_1_111C(0.1f);
    yaw = 3.141592653589793 * player->yaw / 180.0;
    c = cos(yaw);
    s = sin(yaw);
    fwd.x = s;
    fwd.y = 0.0f;
    fwd.z = c;
    dot = PSVECDotProduct(&fwd, dir);
    speed = 0.0f;
    if (dot > 0.0f) {
        speed = 7.0f * (1.6666666666666667 * dot) * player->speed;
        PSVECScale(&fwd, &move, speed);
        PSVECAdd(&move, &player->pos, &player->pos);
    }
    right = turn / 200.0f;
    left = -turn / 200.0f;
    right += speed / 500.0f;
    left += speed / 500.0f;
    fn_1_12F20(player->solo, left, right);
}

/* The one player's machine: its body and four moving parts, with their motions paused. */
M725_SOLOGEAR *fn_1_12B4C(M725_SOLOGEAR *gear)
{
    gear->active = 0;
    gear->hidden = 0;
    fn_1_2859C(&gear->models[0], 0x670005);
    fn_1_2859C(&gear->models[1], 0x67000A);
    fn_1_2859C(&gear->models[2], 0x67000B);
    fn_1_2859C(&gear->models[3], 0x67000C);
    fn_1_2859C(&gear->models[4], 0x67000D);
    gear->time1 = 0.0f;
    gear->time2 = 0.0f;
    gear->time3 = 0.0f;
    gear->time4 = 0.0f;
    fn_1_28DDC(&gear->models[0], 2);
    fn_1_28E14(&gear->models[0], 1);
    fn_1_294A0(&gear->models[0]);
    fn_1_28DDC(&gear->models[1], 2);
    fn_1_28E14(&gear->models[1], 1);
    fn_1_28A48(&gear->models[1], HU3D_MOTATTR_LOOP);
    fn_1_28A48(&gear->models[1], 0x40000040);
    fn_1_28A80(&gear->models[1], 0x40000002);
    fn_1_294A0(&gear->models[1]);
    fn_1_28DDC(&gear->models[2], 2);
    fn_1_28E14(&gear->models[2], 1);
    fn_1_294A0(&gear->models[2]);
    fn_1_28A48(&gear->models[2], HU3D_MOTATTR_LOOP);
    fn_1_28A48(&gear->models[2], 0x40000040);
    fn_1_28A80(&gear->models[2], 0x40000002);
    fn_1_28DDC(&gear->models[3], 2);
    fn_1_28E14(&gear->models[3], 1);
    fn_1_28A48(&gear->models[3], HU3D_MOTATTR_LOOP);
    fn_1_28A48(&gear->models[3], 0x40000040);
    fn_1_28A80(&gear->models[3], 0x40000002);
    fn_1_294A0(&gear->models[3]);
    fn_1_28DDC(&gear->models[4], 2);
    fn_1_28E14(&gear->models[4], 1);
    fn_1_294A0(&gear->models[4]);
    fn_1_28A48(&gear->models[4], HU3D_MOTATTR_LOOP);
    fn_1_28A48(&gear->models[4], 0x40000040);
    fn_1_28A80(&gear->models[4], 0x40000002);
    fn_1_294A0(&gear->models[4]);
    gear->len1 = fn_1_29B08(&gear->models[1]);
    gear->len2 = fn_1_29B08(&gear->models[2]);
    gear->len3 = fn_1_29B08(&gear->models[3]);
    gear->len4 = fn_1_29B08(&gear->models[4]);
    gear->pos[0].x = 0.0f;
    gear->pos[0].y = 0.0f;
    gear->pos[0].z = 0.0f;
    gear->pos[1].x = 0.0f;
    gear->pos[1].y = 0.0f;
    gear->pos[1].z = 0.0f;
    gear->pos[2].x = 0.0f;
    gear->pos[2].y = 0.0f;
    gear->pos[2].z = 0.0f;
    gear->rot[0].x = 0.0f;
    gear->rot[0].y = 0.0f;
    gear->rot[0].z = 0.0f;
    gear->rot[1].x = 0.0f;
    gear->rot[1].y = 0.0f;
    gear->rot[1].z = 0.0f;
    gear->rot[2].x = 0.0f;
    gear->rot[2].y = 0.0f;
    gear->rot[2].z = 0.0f;
    return gear;
}

float fn_1_12ED0(float time, float add)
{
    return M725_TimeAdd(time, add);
}

/* Runs the one player's tracks: the left pair by left, the right pair by right. */
void fn_1_12F20(M725_SOLOGEAR *gear, float left, float right)
{
    gear->time1 = M725_TimeAdd(gear->time1, left);
    gear->time2 = M725_TimeAdd(gear->time2, right);
    gear->time3 = M725_TimeAdd(gear->time3, left);
    gear->time4 = M725_TimeAdd(gear->time4, right);
}

/* Hides the one player's machine. */
void fn_1_1310C(M725_SOLOGEAR *gear)
{
    gear->hidden = TRUE;
    fn_1_28A48(&gear->models[0], 1);
    fn_1_28A48(&gear->models[1], 1);
    fn_1_28A48(&gear->models[2], 1);
    fn_1_28A48(&gear->models[3], 1);
    fn_1_28A48(&gear->models[4], 1);
}

/* Shows the one player's machine again and stops its motions. */
void fn_1_13178(M725_SOLOGEAR *gear)
{
    gear->hidden = FALSE;
    fn_1_28A80(&gear->models[0], 1);
    fn_1_28A80(&gear->models[1], 1);
    fn_1_28A80(&gear->models[2], 1);
    fn_1_28A80(&gear->models[3], 1);
    fn_1_28A80(&gear->models[4], 1);
    fn_1_294A0(&gear->models[0]);
    fn_1_294A0(&gear->models[1]);
    fn_1_294A0(&gear->models[2]);
    fn_1_294A0(&gear->models[3]);
    fn_1_294A0(&gear->models[4]);
}

/* Plays the solo machine's firing motion from the start. */
void fn_1_1320C(M725_SOLOGEAR *gear)
{
    fn_1_28A80(&gear->models[0], HU3D_MOTATTR_LOOP);
    fn_1_28A80(&gear->models[0], 0x40000040);
    fn_1_28A80(&gear->models[0], 0x40000002);
    fn_1_298FC(&gear->models[0], 0.0f);
}

/* Puts the one player's machine at pos facing yaw: every piece at pos (the tracks spread
   and tilted while boosted, throwing up dust). */
void fn_1_13278(M725_SOLOGEAR *gear, HuVecF *pos, float yaw)
{
    M725_EFFECT *eff;

    M725_VecCopy(&gear->pos[0], M725_VecCopy(&gear->pos[1], M725_VecCopy(&gear->pos[2], M725_VecCopy(&gear->pos[3], M725_VecCopy(&gear->pos[4], pos)))));
    gear->rot[0].x = 0.0f;
    gear->rot[0].y = 0.0f;
    gear->rot[0].z = 0.0f;
    gear->rot[1].x = 0.0f;
    gear->rot[1].y = 0.0f;
    gear->rot[1].z = 0.0f;
    gear->rot[2].x = 0.0f;
    gear->rot[2].y = 0.0f;
    gear->rot[2].z = 0.0f;
    gear->rot[3].x = 0.0f;
    gear->rot[3].y = 0.0f;
    gear->rot[3].z = 0.0f;
    gear->rot[4].x = 0.0f;
    gear->rot[4].y = 0.0f;
    gear->rot[4].z = 0.0f;
    gear->rot[4].y = yaw;
    gear->rot[3].y = yaw;
    gear->rot[2].y = yaw;
    gear->rot[1].y = yaw;
    gear->rot[0].y = yaw;
    if (gear->active) {
        if ((fn_1_2B16C() & 3) == 0) {
            eff = fn_1_1B910(sizeof(M725_EFFECT));
            if (eff) {
                eff = fn_1_62E0(eff, &gear->pos[0]);
            }
        }
        gear->pos[1].x += 40.0;
        gear->pos[2].x -= 40.0;
        gear->pos[1].y -= 15.0;
        gear->pos[2].y -= 30.0;
        gear->pos[3].x += 40.0;
        gear->pos[4].x -= 40.0;
        gear->pos[3].y -= 15.0;
        gear->pos[4].y -= 30.0;
        gear->rot[0].z = -10.0f;
        gear->rot[1].z = 8.0f;
        gear->rot[2].z = -20.0f;
        gear->rot[3].z = 8.0f;
        gear->rot[4].z = -20.0f;
    }
}

void fn_1_135D0(HuVecF *piece, HuVecF *mid, HuVecF *vel, HuVecF *spin)
{
    M725_PieceFly(piece, mid, vel, spin);
}

/* The one player's machine is destroyed: every piece flies off and the motions stop. */
void fn_1_13824(M725_SOLOGEAR *gear)
{
    M725_PieceFly(&gear->pos[0], &gear->pos[0], &gear->vel[0], &gear->spin[0]);
    M725_PieceFly(&gear->pos[1], &gear->pos[0], &gear->vel[1], &gear->spin[1]);
    M725_PieceFly(&gear->pos[2], &gear->pos[0], &gear->vel[2], &gear->spin[2]);
    M725_PieceFly(&gear->pos[3], &gear->pos[0], &gear->vel[3], &gear->spin[3]);
    M725_PieceFly(&gear->pos[4], &gear->pos[0], &gear->vel[4], &gear->spin[4]);
    fn_1_29598(&gear->models[0]);
    fn_1_29598(&gear->models[1]);
    fn_1_29598(&gear->models[2]);
    fn_1_29598(&gear->models[3]);
    fn_1_29598(&gear->models[4]);
}

void fn_1_142F0(HuVecF *ang, HuVecF *spin)
{
    M725_AngAdd(ang, spin);
}

/* The one player's wreck: the pieces fly and spin, trailing smoke, until they are up out of
   sight; then the machine is hidden. */
void fn_1_1444C(M725_SOLOGEAR *gear)
{
    M725_EFFECT *eff;

    if (gear->pos[0].y > 5000.0f) {
        gear->active = 1;
        gear->hidden = 1;
        fn_1_28A48(&gear->models[0], 1);
        fn_1_28A48(&gear->models[1], 1);
        fn_1_28A48(&gear->models[2], 1);
        fn_1_28A48(&gear->models[3], 1);
        fn_1_28A48(&gear->models[4], 1);
        return;
    }
    PSVECAdd(&gear->pos[0], &gear->vel[0], &gear->pos[0]);
    PSVECAdd(&gear->pos[1], &gear->vel[1], &gear->pos[1]);
    PSVECAdd(&gear->pos[2], &gear->vel[2], &gear->pos[2]);
    PSVECAdd(&gear->pos[3], &gear->vel[3], &gear->pos[3]);
    PSVECAdd(&gear->pos[4], &gear->vel[4], &gear->pos[4]);
    M725_AngAdd(&gear->rot[0], &gear->spin[0]);
    M725_AngAdd(&gear->rot[1], &gear->spin[1]);
    M725_AngAdd(&gear->rot[2], &gear->spin[2]);
    M725_AngAdd(&gear->rot[3], &gear->spin[3]);
    M725_AngAdd(&gear->rot[4], &gear->spin[4]);
    eff = fn_1_1B910(sizeof(M725_EFFECT));
    if (eff) {
        eff = fn_1_5B80(eff, &gear->pos[0]);
    }
    eff = fn_1_1B910(sizeof(M725_EFFECT));
    if (eff) {
        eff = fn_1_5B80(eff, &gear->pos[0]);
    }
    eff = fn_1_1B910(sizeof(M725_EFFECT));
    if (eff) {
        eff = fn_1_5B80(eff, &gear->pos[1]);
    }
    eff = fn_1_1B910(sizeof(M725_EFFECT));
    if (eff) {
        eff = fn_1_5B80(eff, &gear->pos[2]);
    }
    eff = fn_1_1B910(sizeof(M725_EFFECT));
    if (eff) {
        eff = fn_1_5B80(eff, &gear->pos[3]);
    }
    eff = fn_1_1B910(sizeof(M725_EFFECT));
    if (eff) {
        eff = fn_1_5B80(eff, &gear->pos[4]);
    }
}

/* Draws the one player's machine (hidden, or flashing after a hit) and sets its tracks'
   motions. */
void fn_1_14BFC(M725_SOLOGEAR *gear, s32 blink)
{
    float a;
    float b;

    if ((blink & 1) || gear->hidden) {
        fn_1_28A48(&gear->models[0], 1);
        fn_1_28A48(&gear->models[1], 1);
        fn_1_28A48(&gear->models[2], 1);
        fn_1_28A48(&gear->models[3], 1);
        fn_1_28A48(&gear->models[4], 1);
    }
    else {
        fn_1_28A80(&gear->models[0], 1);
        fn_1_28A80(&gear->models[1], 1);
        fn_1_28A80(&gear->models[2], 1);
        fn_1_28A80(&gear->models[3], 1);
        fn_1_28A80(&gear->models[4], 1);
    }
    fn_1_28BF8(&gear->models[0], &gear->rot[0]);
    fn_1_28B68(&gear->models[0], &gear->pos[0]);
    fn_1_28BF8(&gear->models[1], &gear->rot[1]);
    fn_1_28B68(&gear->models[1], &gear->pos[1]);
    fn_1_28BF8(&gear->models[2], &gear->rot[2]);
    fn_1_28B68(&gear->models[2], &gear->pos[2]);
    fn_1_28BF8(&gear->models[3], &gear->rot[3]);
    fn_1_28B68(&gear->models[3], &gear->pos[3]);
    fn_1_28BF8(&gear->models[4], &gear->rot[4]);
    fn_1_28B68(&gear->models[4], &gear->pos[4]);
    a = gear->time1 * gear->len1;
    b = gear->time2 * gear->len2;
    fn_1_299A4(&gear->models[1], a, a);
    fn_1_298FC(&gear->models[1], a);
    fn_1_299A4(&gear->models[2], b, b);
    fn_1_298FC(&gear->models[2], b);
    a = gear->time3 * gear->len3;
    b = gear->time4 * gear->len4;
    fn_1_299A4(&gear->models[3], a, a);
    fn_1_298FC(&gear->models[3], a);
    fn_1_299A4(&gear->models[4], b, b);
    fn_1_298FC(&gear->models[4], b);
}

/* An item on a spot: a copy of the item model, waiting there. */
M725_ITEM *fn_1_14DF8(M725_ITEM *item, M725_MODEL *src, HuVecF *pos, s32 kind)
{
    fn_1_26C50(&item->node);
    item->alive = 1;
    item->pos.x = pos->x;
    item->pos.y = pos->y;
    item->pos.z = pos->z;
    item->kind = kind;
    fn_1_2889C(&item->model, src);
    fn_1_26D14(&item->node, &lbl_1_bss_1BC);
    fn_1_28DDC(&item->model, 1);
    fn_1_28A48(&item->model, 0x4000);
    fn_1_28A48(&item->model, 0x40000002);
    fn_1_28A80(&item->model, 1);
    fn_1_28B68(&item->model, &item->pos);
    fn_1_294A0(&item->model);
    item->rot.z = 0.0f;
    item->rot.y = 0.0f;
    item->rot.x = 0.0f;
    item->frame = fn_1_2B16C();
    M725_SETSTATE(item, lbl_1_data_468);
    return item;
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_14F30(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* Deletes every item. */
void fn_1_14F88(void)
{
    while (!M725_ListEmpty(&lbl_1_bss_1BC)) {
        M725_LINKNODE *node = lbl_1_bss_1BC.next;
        M725_ITEM *item = (M725_ITEM *)node;
        if (item) {
            M725_ItemDelete(item);
        }
    }
}

/* from m756DLL/game:fn_1_FE0 */
void fn_1_15074(void)
{
    fn_1_172FC(&lbl_1_bss_1BC, (void (*)(void *))fn_1_150A4);
}

/* An item's frame: its state, then its model follows it. */
void fn_1_150A4(M725_ITEM *item)
{
    M725_CALLPTMF1(item->state, item);
    fn_1_150E4(item);
}

void fn_1_150E4(M725_ITEM *item)
{
    fn_1_28BF8(&item->model, &item->rot);
    fn_1_28B68(&item->model, &item->pos);
}

void fn_1_15124(void)
{
}

/* from m748DLL/game:fn_1_538 */
void fn_1_15128(M725_ITEM *item)
{
    M725_ItemTake(item);
}

/* A taken item: deleted once its motion has played. */
void fn_1_151C4(M725_ITEM *item)
{
    if (fn_1_29D4C(&item->model) && item) {
        M725_ItemDelete(item);
    }
}

void fn_1_15248(void)
{
}

/* from m748DLL/game:fn_1_9F8 */
void fn_1_1524C(void)
{
    M725_ITEM *it = M725_ItemFirst();
    M725_LINKNODE *end = &lbl_1_bss_1BC;

    while ((M725_LINKNODE *)it != end) {
        if (it->alive) {
            M725_ItemTake(it);
        }
        {
            M725_LINKNODE *next = it->node.prev;
            it = (M725_ITEM *)next;
        }
    }
}

void fn_1_15328(HuVecF *pos, HuVecF *center, HuVecF *ofs)
{
    M725_PostPush4(pos, center, ofs);
}

void fn_1_15630(HuVecF *pos, HuVecF *a, HuVecF *b, HuVecF *center)
{
    M725_WallPush(pos, a, b, center);
}

/* Keeps the four walls of a box round pos (its corners at pos + corner[i]) 60 away from
   center, moving pos. */
void fn_1_15964(HuVecF *pos, HuVecF *center, HuVecF *corner)
{
    M725_WallPush(pos, &corner[0], &corner[1], center);
    M725_WallPush(pos, &corner[1], &corner[2], center);
    M725_WallPush(pos, &corner[2], &corner[3], center);
    M725_WallPush(pos, &corner[3], &corner[0], center);
}

/* Keeps a box (corners at pos + corner[i]) off the items still on their spots. */
void fn_1_163B4(HuVecF *pos, HuVecF *corner)
{
    M725_ITEM *item = M725_ItemFirst();
    M725_LINKNODE *head = &lbl_1_bss_1BC;
    float dx;
    float dz;
    float dist;

    while ((M725_LINKNODE *)item != head) {
        if (item->alive) {
            dx = pos->x - item->pos.x;
            dz = pos->z - item->pos.z;
            dist = M725_Sqrt(dx * dx + dz * dz);
            if (dist < 400.0) {
                M725_PostPush4(pos, &item->pos, corner);
                fn_1_15964(pos, &item->pos, corner);
            }
        }
        item = (M725_ITEM *)item->node.prev;
    }
}

void fn_1_16884(HuVecF *pos, HuVecF *center, HuVecF *ofs, float radius)
{
    M725_PostPush3(pos, center, ofs, radius);
}

/* Keeps a player's three points (pos + ofs[i]) radius + 60 off the items still on their
   spots. */
void fn_1_16B88(HuVecF *pos, HuVecF *ofs, float radius)
{
    M725_ITEM *item = M725_ItemFirst();
    M725_LINKNODE *head = &lbl_1_bss_1BC;
    float dx;
    float dz;
    float dist;

    while ((M725_LINKNODE *)item != head) {
        if (item->alive) {
            dx = pos->x - item->pos.x;
            dz = pos->z - item->pos.z;
            dist = M725_Sqrt(dx * dx + dz * dz);
            if (dist < 400.0) {
                M725_PostPush3(pos, &item->pos, ofs, radius);
            }
        }
        item = (M725_ITEM *)item->node.prev;
    }
}

/* A shot at pos: TRUE when it hits an item still on its spot. The one player's shots (take)
   knock the item off. */
u8 fn_1_17030(HuVecF *pos, u8 take)
{
    M725_ITEM *item = M725_ItemFirst();
    M725_LINKNODE *head = &lbl_1_bss_1BC;
    float dx;
    float dz;
    float dist;

    while ((M725_LINKNODE *)item != head) {
        if (item->alive) {
            dx = pos->x - item->pos.x;
            dz = pos->z - item->pos.z;
            dist = M725_Sqrt(dx * dx + dz * dz);
            if (dist < 60.0) {
                if (take) {
                    fn_1_18AF8(1, 0x5BC, &item->pos);
                    M725_ItemTake(item);
                }
                return TRUE;
            }
        }
        item = (M725_ITEM *)item->node.prev;
    }
    return FALSE;
}

/* from m756DLL/game:fn_1_175C */
void fn_1_172FC(M725_LINKNODE *head, void (*func)(void *))
{
    M725_LINKNODE *end = head;
    M725_LINKNODE *first = head->prev;
    M725_LINKNODE *f = first;
    fn_1_1735C(f, end, func);
}

/* from m756DLL/game:fn_1_17BC */
void fn_1_1735C(M725_LINKNODE *it, M725_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M725_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* from m756DLL/game:fn_1_181C */
void fn_1_173BC(void)
{
    M725_LINKNODE *head = &lbl_1_bss_1BC;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_17414, &lbl_1_bss_1B0);
}

/* list<T> destructor; from m735DLL/game:fn_1_3684 */
M725_LINKNODE *fn_1_17414(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

const s32 lbl_1_rodata_B0[7] = { 0, 1161519223, 1160987816, -1093558858, 0, -2147483648, 1063882730 };
const float lbl_1_rodata_CC[3] = { 0.100000001f, -1.0f, -0.100000001f };
const HuVecF lbl_1_rodata_E8[4] = { { 1500.0f, 0.0f, 0.0f }, { -1500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1500.0f }, { 0.0f, 0.0f, 1500.0f } };
const HuVecF lbl_1_rodata_11C = { 0.0f, 600.0f, 1700.0f };
const HuVecF lbl_1_rodata_128 = { 0.0f, 300.0f, 0.0f };
const s32 lbl_1_rodata_138[3] = { 6750230, 6750232, 6750231 };
const s32 lbl_1_rodata_148[8] = { -1, -2139029505, -2130738945, -2130706433, -8355585, -8323073, -32513, -1 };
const s32 lbl_1_rodata_1A4[9] = { -65281, -65281, -65281, -786177, -2096897, -2096897, -520158977, -520158977, 0 };
const s32 lbl_1_rodata_1E8[8] = { -1, -16129, -32513, -48897, -65281, -4194049, -8388353, -12582657 };
const HuVecF lbl_1_rodata_228 = { 0.0f, 0.0f, 20.0f };
const GXColor lbl_1_rodata_234 = { 255, 0, 0, 192 };
const HuVecF lbl_1_rodata_244 = { 0.0f, 0.0f, 20.0f };
const GXColor lbl_1_rodata_250 = { 255, 0, 0, 192 };
const GXColor lbl_1_rodata_254 = { 255, 255, 0, 192 };
const HuVecF lbl_1_rodata_264 = { 0.0f, 0.0f, 100.0f };
const GXColor lbl_1_rodata_270 = { 0, 0, 0, 128 };
const HuVecF lbl_1_rodata_2FC = { -625.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_308 = { 625.0f, 0.0f, 0.0f };
const u32 lbl_1_rodata_360[2] = { 0xBA0010, 0xBA0011 };
const HuVecF lbl_1_rodata_398[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 480.0f, 0.0f }, { 288.0f, 480.0f, 0.0f }, { 576.0f, 480.0f, 0.0f } };
const HuVecF lbl_1_rodata_3C8 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_3E8 = { 0.0f, 0.0f, 0.0f };
const M725_VECPAIR lbl_1_rodata_3F4 = { { { 0.0f, 80.0f, 0.0f }, { 0.0f, 50.0f, -30.0f } } };
const float lbl_1_rodata_424[5] = { 1.5f, 60.0f, 0.0f, 3.21875f, 0.0f };
const float lbl_1_rodata_438[2] = { 8.333333f, 0.0f };
const HuVecF lbl_1_rodata_440 = { 0.0f, 0.0f, 0.0f };
const float lbl_1_rodata_484[4] = { 0.7f, 0.8f, 0.9f, 1.0f };
const HuVecF lbl_1_rodata_498 = { 0.0f, 92.5f, 206.0f };
const u32 lbl_1_rodata_4EC[4] = { 0x670006, 0x670007, 0x670008, 0x670009 };
const M725_WHEELOFS lbl_1_rodata_508 = { { { { 85.0f, 37.5f, 105.0f }, { -85.0f, 37.5f, 105.0f }, { 85.0f, 37.5f, 25.0f }, { -85.0f, 37.5f, 25.0f }, { 85.0f, 37.5f, -55.0f }, { -85.0f, 37.5f, -55.0f } }, { { 95.0f, 37.5f, 105.0f }, { -95.0f, 37.5f, 105.0f }, { 95.0f, 37.5f, 25.0f }, { -95.0f, 37.5f, 25.0f }, { 95.0f, 37.5f, -55.0f }, { -95.0f, 37.5f, -55.0f } } } };
const float lbl_1_rodata_5C8[6] = { 5000.0f, 0.0f, 3.21875f, 0.0f, 60.0f, 0.0f };
const HuVecF lbl_1_rodata_638[2][3] = { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -39.0f }, { 0.0f, 0.0f, 39.0f } }, { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -34.0f }, { 0.0f, 0.0f, 34.0f } } };
const HuVecF lbl_1_rodata_6C8 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_71C = { 0.0f, 0.0f, 1.0f };
const float lbl_1_rodata_728[4] = { 0.7f, 0.8f, 0.9f, 1.0f };
const HuVecF lbl_1_rodata_740 = { 0.0f, 120.0f, 260.0f };
const float lbl_1_rodata_7C8[6] = { 5000.0f, 0.0f, 3.21875f, 0.0f, 60.0f, 0.0f };
M725_PTMF lbl_1_data_0 = { 0, -1, fn_1_474 };
HuVecF lbl_1_data_C = { 0.0f, 0.0f, 0.0f };
M725_PTMF lbl_1_data_18 = { 0, -1, fn_1_6B4 };
M725_PTMF lbl_1_data_24 = { 0, -1, fn_1_CD0 };
HuVecF lbl_1_data_30 = { 0.0f, 0.0f, 0.0f };
M725_PTMF lbl_1_data_3C = { 0, -1, fn_1_F14 };
void *lbl_1_data_48[12] = { NULL, NULL, fn_1_1E58, fn_1_1EF0, fn_1_20B0, fn_1_23D4, NULL, NULL, fn_1_2498, fn_1_2490, fn_1_20EC, NULL };
void *lbl_1_data_78[5] = { NULL, NULL, fn_1_2658, fn_1_2830, fn_1_2744 };
void *lbl_1_data_8C[5] = { NULL, NULL, fn_1_28F8, NULL, fn_1_29BC };
M725_PTMF lbl_1_data_A0 = { 0, -1, fn_1_2F48 };
M725_PTMF lbl_1_data_AC = { 0, -1, fn_1_2F48 };
M725_PTMF lbl_1_data_B8 = { 0, -1, fn_1_2F50 };
M725_PTMF lbl_1_data_C4 = { 0, -1, fn_1_2BD0 };
M725_PTMF lbl_1_data_D0 = { 0, -1, fn_1_2F4C };
M725_PTMF lbl_1_data_DC = { 0, -1, fn_1_2F50 };
void *lbl_1_data_E8[5] = { NULL, NULL, fn_1_2B04, fn_1_308C, fn_1_31FC };
char lbl_1_data_FC[] = "vector::insert length error\n";
char lbl_1_data_119[] = "Memory allocation failure";
HuVecF lbl_1_data_138 = { 0.0f, 0.0f, 0.0f };
void *lbl_1_data_144[5] = { NULL, NULL, fn_1_3A18, fn_1_3B34, fn_1_3B4C };
void *lbl_1_data_158[6] = { NULL, NULL, fn_1_76D0, fn_1_799C, fn_1_7820, NULL };
void *lbl_1_data_170[6] = { NULL, NULL, fn_1_7CEC, fn_1_9750, fn_1_9730, NULL };
M725_PTMF lbl_1_data_188 = { 0, -1, fn_1_AFBC };
M725_PTMF lbl_1_data_194 = { 0, -1, fn_1_A84C };
M725_PTMF lbl_1_data_1A0 = { 0, -1, fn_1_A930 };
M725_PTMF lbl_1_data_1AC = { 0, -1, fn_1_A8D8 };
M725_PTMF lbl_1_data_1B8 = { 0, -1, fn_1_B1A4 };
M725_PTMF lbl_1_data_1C4 = { 0, -1, fn_1_B468 };
char lbl_1_data_1D0[] = "vector::at index out of range";
char lbl_1_data_1EE[] = "vector::insert length error\n";
char lbl_1_data_20B[] = "Memory allocation failure";
char lbl_1_data_225[] = "vector::reserve length error\n";
s32 lbl_1_data_248[4][16] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 3 }, { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 3 }, { 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 3, 3 }, { 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 3 } };
char lbl_1_data_348[] = "Car::%f %f %f\n";
M725_PTMF lbl_1_data_358 = { 0, -1, fn_1_B34C };
s32 lbl_1_data_368[4][16] = { { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 3, 4 }, { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 3, 4, 4 }, { 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 3, 4, 4, 4, 4 }, { 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 4, 4, 4 } };
M725_PTMF lbl_1_data_468 = { 0, -1, fn_1_15124 };
M725_PTMF lbl_1_data_474 = { 0, -1, fn_1_151C4 };
M725_DTORLINK lbl_1_bss_0;
M725_LINKNODE lbl_1_bss_C;
s8 lbl_1_bss_14;
M725_DTORLINK lbl_1_bss_18;
M725_LINKNODE lbl_1_bss_24;
s8 lbl_1_bss_2C;
struct M725_SPRITES_s *lbl_1_bss_30;
s32 lbl_1_bss_38;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_40;
struct M725_GUNS_s *lbl_1_bss_44;
struct M725_SPOTS_s *lbl_1_bss_48;
struct M725_STAGE_s *lbl_1_bss_4C;
void *lbl_1_bss_50;
s32 lbl_1_bss_60;
s32 lbl_1_bss_64;
s32 lbl_1_bss_68;
M725_FITTARGET lbl_1_bss_70[4];
M725_DTORLINK lbl_1_bss_B0;
M725_LINKNODE lbl_1_bss_BC;
float lbl_1_bss_C4;
s8 lbl_1_bss_C8;
M725_DTORLINK lbl_1_bss_CC;
M725_LINKNODE lbl_1_bss_D8;
s8 lbl_1_bss_E0;
M725_DTORLINK lbl_1_bss_E4;
M725_LINKNODE lbl_1_bss_F0;
M725_DTORLINK lbl_1_bss_F8;
M725_LINKNODE lbl_1_bss_104;
M725_DTORLINK lbl_1_bss_10C;
M725_LINKNODE lbl_1_bss_118;
M725_DTORLINK lbl_1_bss_120;
M725_LINKNODE lbl_1_bss_12C;
M725_DTORLINK lbl_1_bss_134;
M725_LINKNODE lbl_1_bss_140;
float lbl_1_bss_148;
u8 lbl_1_bss_14C;
s32 lbl_1_bss_150;
double lbl_1_bss_158;
s8 lbl_1_bss_160;
double lbl_1_bss_168;
s8 lbl_1_bss_170;
s32 lbl_1_bss_178;
s32 lbl_1_bss_17C;
s32 lbl_1_bss_180;
M725_DTORLINK lbl_1_bss_184;
M725_LINKNODE lbl_1_bss_190;
float lbl_1_bss_198;
s32 lbl_1_bss_1A0;
s32 lbl_1_bss_1A4;
s32 lbl_1_bss_1A8;
M725_DTORLINK lbl_1_bss_1B0;
M725_LINKNODE lbl_1_bss_1BC;

/* The static initializers of the game file, in link order. */
__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = { fn_1_12B0, fn_1_2400, fn_1_2500, fn_1_38F4, fn_1_6FD8, fn_1_7A20, fn_1_BC60, fn_1_117D0, fn_1_173BC };
