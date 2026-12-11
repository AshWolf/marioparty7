#ifndef _MG_SCORE_H
#define _MG_SCORE_H

#include "dolphin/types.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
// TODO: #include "datanum/mgconst.h" once Mario Party 7 data/message numbers are generated
#include "humath.h"

#define MGSCORE_DIGIT_MAX 7

typedef struct MgScore_s {
    int mode;
    int prevMode;
    HuVec2f pos;
    HuVec2f scale;
    HuVec2f digitScale;
    HuVec2f unitOfs;
    float zRot;
    float digitW;
    float tpLvl;
    u8 r;
    u8 g;
    u8 b;
    float value; //0x38
    int maxDigit; //0x3C
    int unk40; //0x40
    HUSPRID *sprId; //0x44
    HUSPR_GROUPID grpId;
    s16 prio;
    BOOL dispF;
    BOOL validF;
    BOOL dispLeadZeroF;
    ANIMDATA *digitAnim; //0x58
    HUPROCESS * proc;
} MGSCORE;


MGSCORE *MgScoreCreate(int digitFile, int unitFile, BOOL dispLeadZeroF);
MGSCORE *MgScoreInit(int digitFile);
void MgScoreKill(MGSCORE *score);
int MgScoreModeGet(MGSCORE *score);
void MgScoreValueIntSet(MGSCORE *score, int value);
void MgScoreValueSet(MGSCORE *score, float value);
int MgScoreValueGet(MGSCORE *score);
void MgScorePosSet(MGSCORE *score, float posX, float posY);
void MgScorePosGet(MGSCORE *score, float *posX, float *posY);
void MgScoreScaleSet(MGSCORE *score, float scaleX, float scaleY);
void MgScoreScaleGet(MGSCORE *score, float *scaleX, float *scaleY);
void MgScoreDigitScaleSet(MGSCORE *score, float scaleX, float scaleY);
void MgScoreZRotSet(MGSCORE *score, float zRot);
void MgScoreZRotGet(MGSCORE *score, float *zRot);
void MgScoreTPLvlSet(MGSCORE *score, float tpLvl);
void MgScoreTPLvlGet(MGSCORE *score, float *tpLvl);
void MgScoreColorSet(MGSCORE *score, u8 r, u8 g, u8 b);
void MgScoreDigitNumSet(MGSCORE *score, int maxDigit);
void MgScoreDigitNumGet(MGSCORE *score, int *maxDigit);
void MgScoreDigitWidthSet(MGSCORE *score, float digitW);
void MgScoreDigitWidthGet(MGSCORE *score, float *digitW);
void MgScoreDispOn(MGSCORE *score);
void MgScoreSpeedSet(MGSCORE *score, int speed);
void MgScoreDispOff(MGSCORE *score);
void MgScorePriSet(MGSCORE *score, s16 arg1);
void MgScoreModeDefaultSet(MGSCORE *score);
void MgScoreUnitSet(MGSCORE *score, int unitNo);

#endif