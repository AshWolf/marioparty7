#ifndef _GAME_GAMEMES_H
#define _GAME_GAMEMES_H

#include "humath.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/data.h"
// TODO: #include "datanum/gamemes.h" once Mario Party 7 data/message numbers are generated
// TODO: #include "messnum/mg_inst_sys.h" once Mario Party 7 data/message numbers are generated

#include "stdarg.h"

#define GAMEMES_ID_NONE -1

#define GAMEMES_MAX 8

#define GAMEMES_SPR_MAX 16

typedef enum {
	GAMEMES_TYPE_NULL = 0, //0
	GAMEMES_TYPE_TIMER, //1
	GAMEMES_TYPE_MG, //2
	GAMEMES_TYPE_MG_2VS2, //3
	GAMEMES_TYPE_MG_WIN, //4
	GAMEMES_TYPE_MG_1VS3, //5
	GAMEMES_TYPE_MG_BATTLE, //6
	GAMEMES_TYPE_MG_4P, //7
	GAMEMES_TYPE_MG_KOOPA, //8
	GAMEMES_TYPE_MG_LAST, //9
	GAMEMES_TYPE_MG_KETTOU, //10
	GAMEMES_TYPE_MG_DONKEY, //11
	GAMEMES_TYPE_MG_678, //12
	GAMEMES_TYPE_MG_DRAW, //13
	GAMEMES_TYPE_MG_RECORD, //14
	GAMEMES_TYPE_MAX, //15
} GAMEMES_TYPE;

#define GAMEMES_STAT_NONE 0
#define GAMEMES_STAT_EXIST (1 << 0)
#define GAMEMES_STAT_TIMEEND (1 << 2)
#define GAMEMES_STAT_KILL (1 << 3)
#define GAMEMES_STAT_FXPLAY (1 << 4)

#define GAMEMES_DISP_NONE 0
#define GAMEMES_DISP_UPDATE 1
#define GAMEMES_DISP_SET 2
#define GAMEMES_DISP_HIDE 3

#define GAMEMES_SUBMODE_NULL -1
#define GAMEMES_SUBMODE_NONE 0

#define GAMEMES_STR_NONE -1

#define GAMEMES_MG_TYPE_START 0
#define GAMEMES_MG_TYPE_FINISH 1
#define GAMEMES_MG_TYPE_DRAW 2
#define GAMEMES_MG_TYPE_WIN 3
#define GAMEMES_MG_TYPE_LOSE 4
#define GAMEMES_MG_TYPE_CHAMPION 5

#define GAMEMES_MG_WINNER_NONE -1

#define GMesTimerCreate(time) GMesCreate(GAMEMES_TYPE_TIMER, (int)(time), -1, -1)
#define GMesTimerPosCreate(time, x, y) GMesCreate(GAMEMES_TYPE_TIMER, (int)(time), (int)(x), (int)(y))
#define GMesTimerValueSet(GMesId, value) GMesDispSet(GMesId, GAMEMES_DISP_UPDATE, (int)(value))
#define GMesTimerEnd(GMesId) GMesDispSet(GMesId, GAMEMES_DISP_SET, -1)

#define GMesMgStartCreate() GMesCreate(GAMEMES_TYPE_MG, GAMEMES_MG_TYPE_START)
#define GMesMgFinishCreate() GMesCreate(GAMEMES_TYPE_MG, GAMEMES_MG_TYPE_FINISH)
#define GMesMgDrawCreate() GMesCreate(GAMEMES_TYPE_MG, GAMEMES_MG_TYPE_DRAW)
#define GMesFXPlayCheck(GMesId) (GMesStatGet(GMesId) & GAMEMES_STAT_FXPLAY)
#define GMesMgStartTypeCreate(type) GMesCreate(type, GAMEMES_MG_TYPE_START)
#define GMesMgFinishTypeCreate(type) GMesCreate(type, GAMEMES_MG_TYPE_FINISH)
#define GMesMgDrawTypeCreate(type) GMesCreate(type, GAMEMES_MG_TYPE_DRAW)

#define GMesMgWinnerCreate(charNo1, charNo2, charNo3, charNo4) GMesCreate(GAMEMES_TYPE_MG_WIN, GAMEMES_MG_TYPE_WIN, charNo1, charNo2, charNo3, charNo4)
#define GMesMgWinnerTypeCreate(type, charNo1, charNo2, charNo3, charNo4) GMesCreate(GAMEMES_TYPE_MG_WIN, type, charNo1, charNo2, charNo3, charNo4)
#define GMesMgWinnerDrawCreate(type) GMesCreate(GAMEMES_TYPE_MG_WIN, GAMEMES_MG_TYPE_DRAW)


#define GMesRecordCreate(val) GMesCreate(GAMEMES_TYPE_MG_RECORD, val)


typedef s16 GAMEMESID;

typedef struct GameMes_s GAMEMES;

typedef BOOL (*GAMEMES_EXEC)(GAMEMES *mes);
typedef BOOL (*GAMEMES_CREATE)(GAMEMES *mes, va_list args);

typedef struct GameMes_s {
	GAMEMES_EXEC exec; //0x0
	void *buf; //0x4
	HuVec2f pos; //0x8
	HuVec2f scale; //0x10
	float unk18;
	float angle; //0x1C
	float winScale; //0x20
	float unk24;
	s16 time; //0x28
	s16 timeMax; //0x2A
	s16 timerVal; //0x2C
	s16 subMode; //0x2E
	s16 work; //0x30
	s16 charNum; //0x32
	s16 dispMode; //0x34
	s16 dispValue; //0x36
	s16 mesMode; //0x38
	HUSPR_GROUPID grpId[GAMEMES_SPR_MAX]; //0x3A
	HUSPRID sprId[GAMEMES_SPR_MAX]; //0x5A
	u8 mesNo; //0x7A
	u8 stat; //0x7B
	GXColor color; //0x7C
} GAMEMES;

extern GAMEMES GMesData[GAMEMES_MAX];

void GMesInit(void);
void *GMesDataRead(unsigned int dataNum);
void GMesExec(void);

GAMEMESID GMesCreate(s16 mesNo, ...);
GAMEMES *GMesGet(GAMEMESID id);
u8 GMesStatGet(GAMEMESID id);
void GMesPosSet(GAMEMESID id, float posX, float posY);
void GMesDispSet(GAMEMESID id, s16 mode, s16 value);
void GMesKill(GAMEMESID id);
void GMesClose(void);
BOOL GMesKillCheck(void);
void GMesStub(void);
void GMesSprKill(GAMEMES *mes);
int GMesStrCreate(GAMEMES *mes, char *str, s16 flag);
//int GMesStrCopy(GAMEMES *mes, GAMEMESID id);
void GMesPauseCreate(void);
void GMesPauseCancel(void);
void GMesPauseEnable(BOOL enable);
void GMesPracticeCreate(void);
void GMesEnd(void);
void GMesExitCheck(OMOBJ *obj);
GAMEMESID GMesStrWinCreate(GAMEMES *mes, u32 winMessId);

void MgScoreBoxInit(void);
HUSPR_GROUPID MgScoreBoxCreate(s16 sizeX, s16 sizeY);
HUSPR_GROUPID MgScoreBoxCreateChar(s16 sizeX, s16 sizeY, s16 charNo);
HUSPR_GROUPID MgScoreBoxCreateCharMulti(s16 sizeX, s16 sizeY, s16 charNum, u8 *charTbl);
void MgScoreBoxKill(HUSPR_GROUPID gid);
void MgScoreBoxColorSet(HUSPR_GROUPID gid, u8 r, u8 g, u8 b);
void MgScoreBoxCharColorSet(HUSPR_GROUPID gid, s16 charNo);
void MgScoreBoxTPLvlSet(HUSPR_GROUPID gid, float tpLvl);
void MgScoreBoxPosSet(HUSPR_GROUPID gid, float posX, float posY);
void MgScoreBoxDispSet(HUSPR_GROUPID gid, BOOL disp);

BOOL GMesTimerInit(GAMEMES *mes, va_list args);
BOOL GMesTimerExec(GAMEMES *mes);
BOOL GMesMg4PInit(GAMEMES *mes, va_list args);
BOOL GMesMg4PExec(GAMEMES *mes);
BOOL GMesMg2Vs2Init(GAMEMES *mes, va_list args);

BOOL GMesMg2Vs2Exec(GAMEMES *mes);
BOOL GMesMgWinInit(GAMEMES *mes, va_list args);
BOOL GMesMgWinExec(GAMEMES *mes);
BOOL GMesMg1Vs3Init(GAMEMES *mes, va_list args);
BOOL GMesMg1Vs3Exec(GAMEMES *mes);
BOOL GMesMgBattleInit(GAMEMES *mes, va_list args);
BOOL GMesMgBattleExec(GAMEMES *mes);
BOOL GMesMgKoopaInit(GAMEMES *mes, va_list args);
BOOL GMesMgKoopaExec(GAMEMES *mes);
BOOL GMesMgRareInit(GAMEMES *mes, va_list args);

BOOL GMesMgRareExec(GAMEMES *mes);
BOOL GMesMgKettouInit(GAMEMES *mes, va_list args);

BOOL GMesMgKettouExec(GAMEMES *mes);
BOOL GMesMgDonkeyInit(GAMEMES *mes, va_list args);
BOOL GMesMgDonkeyExec(GAMEMES *mes);
BOOL GMesMgSdInit(GAMEMES *mes, va_list args);
BOOL GMesMgSdExec(GAMEMES *mes);
BOOL GMesMgDrawInit(GAMEMES *mes, va_list args);
BOOL GMesMgDrawExec(GAMEMES *mes);
BOOL GMesMgRecordInit(GAMEMES *mes, va_list args);
BOOL GMesMgRecordExec(GAMEMES *mes);

extern GAMEMES GMesData[GAMEMES_MAX];
extern s16 GMesTime;
extern u8 GMesCloseF;
extern unsigned int GMesVWait;
extern int GMesLanguageNo;
extern OMOVL GMesOvlPrev;

#endif
