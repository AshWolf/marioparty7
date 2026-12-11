#ifndef M719DLL_H
#define M719DLL_H

#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/hsfex.h"

typedef struct M719Game_s {
    s16 unk0;
    s16 unk2;
    s32 state;
} M719_GAME;

typedef struct M719_NODE_s {
    float val;
    struct M719_NODE_s *child[3];
} M719_NODE;

typedef struct M719Player_s {
    s32 no;
    s32 charNo;
    s32 grpNo;
    s32 padNo;
    s16 unk10;
    u8 unk12[2];
    s16 *motId;
    s16 curMot;
    u8 unk1A[2];
    HuVecF pos;
    HuVecF unk28;
    HuVecF rot;
    s16 model;
    u8 unk42[6];
    s16 unk48;
    s16 unk4A;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s16 unk5C;
    s16 unk5E;
    s32 unk60;
    float unk64;
    float unk68;
    s16 unk6C;
    s16 unk6E;
    float unk70;
    s32 unk74;
    s32 unk78;
    float wheelRotL;
    float wheelRotR;
    float wheelRotRear;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    s16 unk8E;
    u8 unk90;
    u8 unk91;
    s16 unk92;
    s16 unk94;
    u8 unk96[2];
    float unk98;
    s16 scoreBox;
    u8 unk9E[2];
    MGSCORE *score;
    float boxX;
    float boxY;
    float scoreX;
    float scoreY;
    float scoreOfs;
    s32 type;
    s32 comDif;
    s16 unkC0;
    s16 unkC2;
    s32 unkC4;
    M719_NODE *unkC8;
    float unkCC;
    float unkD0;
    float unkD4;
    float unkD8;
    s32 unkDC;
} M719_PLAYER;

typedef struct M719Vehicle_s {
    s16 model;
    s16 model2;
    s16 *mdlA;
    s16 *mdlB;
    s16 *mdlC;
    s16 unk10;
    s16 meter;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    s32 colorNum;
    u8 *color;
} M719_VEHICLE;

typedef struct M719StageObj_s {
    s16 no;
    s16 model;
    s16 *mot;
    s16 time;
    s16 maxTime;
    HuVecF pos;
    u8 unk18[0xC];
} M719_STAGEOBJ;

typedef struct M719Stage_s {
    M719_STAGEOBJ *obj;
} M719_STAGE;

extern HuVecF lbl_1_data_640[19];
extern HuVecF lbl_1_data_724[9];
extern float lbl_1_data_790[4];
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_20;
extern OMOBJ *lbl_1_bss_128[4];
extern OMOBJ *lbl_1_bss_13C;
extern OMOBJMAN *lbl_1_bss_140;
extern OMOBJ *lbl_1_bss_1D8;
extern s32 lbl_1_bss_1E0;
extern s32 lbl_1_bss_1E4;
extern HuVecF lbl_1_bss_1E8;
extern HuVecF lbl_1_bss_1F4;
extern HuVecF lbl_1_bss_200;
extern OMOBJ *lbl_1_bss_20C;
extern s32 lbl_1_bss_210[9];
extern s32 lbl_1_bss_234[19];
extern s32 lbl_1_bss_280[39][4];

extern HU3D_PARMANID lbl_1_bss_158[64];

HU3D_PARMANID fn_1_74EC(void);
void fn_1_769C(HU3D_PARMANID parManId);
void fn_1_76F0(HU3D_PARMANID parManId, float posX, float posY, float posZ);
void fn_1_7778(HU3D_PARMANID parManId);
void fn_1_77CC(void);
void fn_1_7D9C(void);
void fn_1_7EA4(M719_STAGEOBJ *obj, HuVecF target);
void fn_1_7FB4(M719_STAGEOBJ *obj);
void fn_1_8134(M719_STAGEOBJ *obj);
void fn_1_8D10(OMOBJ *obj);
void fn_1_8EB8(OMOBJ *obj);
void fn_1_8F18(HuVecF *pos);
void fn_1_8F4C(HuVecF *up);
void fn_1_8F80(HuVecF *target);
void fn_1_8FB4(void);
void fn_1_8FEC(HuVecF *pos);
void fn_1_90AC(void);
void fn_1_9104(void);
void fn_1_9214(void);
void fn_1_932C(s32 on);
void fn_1_9444(s32 on);
void fn_1_94F4(void);
void fn_1_9538(float dist, float side);
void fn_1_96E0(M719_VEHICLE *work);
void fn_1_9A1C(M719_VEHICLE *work);
void fn_1_9E08(float r, float g, float b, float a);
void fn_1_9FD0(OMOBJ *obj);
void fn_1_A4C8(OMOBJ *obj);
void fn_1_AA78(void);
void fn_1_AA7C(void);
void fn_1_AAEC(void);
void fn_1_ACF0(void);

#endif
