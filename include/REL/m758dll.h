#ifndef M758DLL_H
#define M758DLL_H

#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "game/gamemes.h"

typedef struct M758_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 charNo; // 0x04
    s16 mdlId; // 0x06
    s16 motId[6]; // 0x08
    s16 motF; // 0x14
    s32 hitF; // 0x18
    s32 unk1C; // 0x1C
    s32 unk20; // 0x20
    u8 unk24[0x58 - 0x24];
    s32 padNo; // 0x58
    u8 unk5C[0x60 - 0x5C];
    s32 score; // 0x60
    s32 unk64; // 0x64
} M758_PLAYER; // size 0x68

typedef struct M758_COM_s {
    s32 unk0;
    s32 unk4;
    s32 unk8; // 0x08
    s32 unkC; // 0x0C
    s32 unk10; // 0x10
    s32 unk14; // 0x14
    u8 unk18[0x1C - 0x18];
    s32 stkX; // 0x1C
    s32 stkY; // 0x20
    s32 btnDown; // 0x24
    s32 btn; // 0x28
    u8 unk2C[0x30 - 0x2C];
    float unk30; // 0x30
} M758_COM; // size 0x34

typedef struct M758_CELL_s {
    s32 unk0; // 0x00
    HuVecF pos; // 0x04
    HuVecF start; // 0x10
    HuVecF end; // 0x1C
    float rotY; // 0x28
} M758_CELL; // size 0x2C

typedef struct M758_FISH_s {
    s16 mdlId; // 0x00
    s16 motId[4]; // 0x02
    u8 unkA[0x10 - 0xA];
    s32 unk10; // 0x10
    u8 unk14[0x18 - 0x14];
    s32 moveF; // 0x18
    MGACTOR *actor; // 0x1C
    HuVecF pos; // 0x20
    HuVecF target; // 0x2C
    HuVecF end; // 0x38
    s32 unk44; // 0x44
    s32 unk48; // 0x48
    s32 unk4C; // 0x4C
    s32 unk50; // 0x50
    s32 unk54; // 0x54
    s32 unk58; // 0x58
    s32 unk5C; // 0x5C
    s32 unk60; // 0x60
    s32 unk64; // 0x64
    s32 unk68; // 0x68
    float rotY; // 0x6C
    float speed; // 0x70
    float rotSpeed; // 0x74
    s16 mdlId2; // 0x78
    u8 unk7A[0x7C - 0x7A];
    s32 cellNo; // 0x7C
    s32 unk80; // 0x80
    s32 unk84; // 0x84
    s32 unk88; // 0x88
    s32 unk8C; // 0x8C
} M758_FISH; // size 0x90

typedef struct M758_CAMPOS_s {
    HuVecF eye;
    HuVecF target;
} M758_CAMPOS;

extern s32 lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_C;
extern s16 lbl_1_bss_10[4][4];
extern M758_CELL lbl_1_bss_30[26];
extern s16 lbl_1_bss_4A8;
extern MGSCORE *lbl_1_bss_4AC[2];
extern HUSPR_GROUPID lbl_1_bss_4B4[2];
extern float lbl_1_bss_4B8;
extern float lbl_1_bss_4BC[2];
extern s32 lbl_1_bss_4C4;
extern s32 lbl_1_bss_4C8;
extern s32 lbl_1_bss_4CC;
extern s32 lbl_1_bss_4D0;
extern s32 lbl_1_bss_4D4;
extern s32 lbl_1_bss_4D8;
extern s16 lbl_1_bss_4DC;
extern s16 lbl_1_bss_4DE;
extern s16 lbl_1_bss_4E0;
extern s32 lbl_1_bss_4E4;
extern s32 lbl_1_bss_4E8;
extern s32 lbl_1_bss_4EC;
extern s32 lbl_1_bss_4F0;
extern s32 lbl_1_bss_4F4;
extern M758_FISH lbl_1_bss_4F8[26];
extern M758_COM lbl_1_bss_1398[2];
extern s32 lbl_1_bss_1400[2];
extern M758_PLAYER lbl_1_bss_1408[2];
extern OM_CAMERA_VIEW lbl_1_bss_14D8;
extern s32 lbl_1_bss_14F4[3];
extern GXColor lbl_1_bss_1500;
extern HuVecF lbl_1_bss_1504;
extern HuVecF lbl_1_bss_1510;
extern s16 lbl_1_bss_151C[4];

void fn_1_3D8(void);
BOOL fn_1_46C(void);
BOOL fn_1_4F8(void);
void fn_1_A34(void);
void fn_1_BE8(void);
BOOL fn_1_DA0(void);
void fn_1_16D0(void);
void fn_1_1724(void);

#endif
