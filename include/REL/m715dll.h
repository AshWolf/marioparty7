#ifndef M715DLL_H
#define M715DLL_H

#include "dolphin.h"
#include "math.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

struct M715_PLAYER_s;

typedef struct M715_COM_s {
    s32 type; // 0x00
    s32 comDif; // 0x04
    struct M715_PLAYER_s *player; // 0x08
    s32 state; // 0x0C
    s32 timer; // 0x10
} M715_COM; // size 0x14

typedef struct M715_PLAYER_s {
    s16 playerNo; // 0x00
    s16 charNo; // 0x02
    s32 padNo; // 0x04
    s16 mdlId; // 0x08
    s16 *mot; // 0x0C
    M715_COM *com; // 0x10
    s32 state; // 0x14
    s32 subState; // 0x18
    s32 timer; // 0x1C
    s32 answer; // 0x20
    s16 answerNum; // 0x24
    s16 role; // 0x26
    HuVecF path[5]; // 0x28
    HuVecF pathParam[5]; // 0x64
    float pathTime[5]; // 0xA0
    s32 pathNum; // 0xB4
    s32 time; // 0xB8
    s32 endTime; // 0xBC
    s32 maxTime; // 0xC0
    HuVecF pos; // 0xC4
    HuVecF oldPos; // 0xD0
    float rotY; // 0xDC
    HuVecF jumpPos; // 0xE0
    s32 jumpTime; // 0xEC
} M715_PLAYER; // size 0xF0

typedef struct M715_HOST_s {
    s16 mdlId; // 0x00
    s16 mdlId2; // 0x02
    u8 unk4[8]; // 0x04
    float rotZ; // 0x0C
    s16 swayTime; // 0x10
    s32 state; // 0x14
    s32 count; // 0x18
    s32 maxCount; // 0x1C
    s32 wait[2]; // 0x20
    s32 time; // 0x28
} M715_HOST; // size 0x2C

typedef struct M715_CLOUD_s {
    s16 mdlId; // 0x00
    HuVecF pos; // 0x04
    HuVecF vel; // 0x10
    u8 unk1C[4]; // 0x1C
    s16 time; // 0x20
} M715_CLOUD; // size 0x24

typedef struct M715_GAME_s {
    s16 mdlId; // 0x00
    s16 lampMdlId[6]; // 0x02
    s16 boxMdlId[5]; // 0x0E
    s16 skyMdlId[2]; // 0x18
    u8 unk1C[4]; // 0x1C
    M715_PLAYER *player; // 0x20
    M715_HOST *host; // 0x24
    MGTIMER *timer; // 0x28
    u8 boxOpen[5]; // 0x2C
    u8 unk31[3]; // 0x31
    s32 moveTime; // 0x34
    s32 posY; // 0x38
    s32 oldPosY; // 0x3C
    s32 boxNo; // 0x40
    s32 mode; // 0x44
    s32 state; // 0x48
    s32 lampOn; // 0x4C
    s32 lampTime; // 0x50
    s32 lampNo; // 0x54
    s32 round; // 0x58
    s32 wait; // 0x5C
    s32 camTime; // 0x60
    M715_CLOUD cloud[9]; // 0x64
} M715_GAME; // size 0x1A8

typedef struct M715_SEQ_s {
    s32 state; // 0x00
    s32 timer; // 0x04
} M715_SEQ;

typedef struct M715_WORK_s {
    OMOBJMAN *objman; // 0x00
    s16 lightId; // 0x04
    HuVecF lightPos; // 0x08
    HuVecF lightDir; // 0x14
    GXColor lightCol; // 0x20
    OM_CAMERA_VIEW camView; // 0x24
    s16 mdlId[17]; // 0x40
    s16 mot[4][12]; // 0x62
    M715_PLAYER player[4]; // 0xC4
    M715_COM com[4]; // 0x484
    M715_HOST host; // 0x4D4
    M715_GAME game; // 0x500
    u8 unk6A8[4]; // 0x6A8
    s32 micType; // 0x6AC
    HUMC_CONTEXTID ctxId; // 0x6B0
    s32 listenOn; // 0x6B4
    M715_SEQ seq; // 0x6B8
} M715_WORK; // size 0x6C0

extern s32 lbl_1_bss_0;
extern M715_WORK lbl_1_bss_4;

void fn_1_B7C(M715_WORK *work);
void fn_1_FB8(M715_WORK *work, HuVecF *pos, HuVecF *target);
void fn_1_119C(M715_WORK *work);
void fn_1_12CC(HUMC_RESPONSE *resp);
void fn_1_13F4(M715_WORK *work);
void fn_1_144C(M715_WORK *work, M715_PLAYER *player);
void fn_1_14FC(M715_WORK *work, M715_PLAYER *player);
void fn_1_1568(M715_WORK *work);
void fn_1_15AC(M715_WORK *work);
void fn_1_15E4(M715_WORK *work);
void fn_1_1744(M715_WORK *work);
void fn_1_1A2C(M715_WORK *work, M715_GAME *game);
void fn_1_1AA8(M715_WORK *work, M715_GAME *game);
void fn_1_1B1C(M715_WORK *work, M715_GAME *game);
void fn_1_1B64(M715_WORK *work, M715_GAME *game);
void fn_1_1D64(M715_WORK *work, M715_GAME *game);
void fn_1_1E38(M715_WORK *work, M715_GAME *game);
void fn_1_1E54(M715_WORK *work, M715_GAME *game);
void fn_1_1F94(M715_WORK *work, M715_GAME *game);
void fn_1_201C(M715_WORK *work, M715_GAME *game);
void fn_1_21A8(M715_WORK *work, M715_GAME *game);
void fn_1_226C(M715_WORK *work, M715_GAME *game);
void fn_1_2898(M715_WORK *work);
void fn_1_346C(M715_WORK *work, M715_HOST *host);
void fn_1_3584(M715_WORK *work, M715_HOST *host);
void fn_1_35BC(M715_WORK *work, M715_HOST *host);
void fn_1_378C(M715_WORK *work, M715_HOST *host);
void fn_1_3870(M715_WORK *work, M715_HOST *host);
void fn_1_3CD0(M715_WORK *work);
void fn_1_3D98(M715_WORK *work, s16 boxNo);
void fn_1_3E5C(M715_WORK *work);
void fn_1_3EE8(M715_WORK *work);
void fn_1_3F60(M715_WORK *work, M715_GAME *game);
void fn_1_45CC(M715_WORK *work, M715_GAME *game);
void fn_1_474C(M715_WORK *work);
void fn_1_4AE4(M715_WORK *work, M715_PLAYER *player);
void fn_1_4EA0(M715_PLAYER *player, s32 num);
void fn_1_4FFC(M715_WORK *work, M715_PLAYER *player);
M715_PLAYER *fn_1_5374(M715_WORK *work, s16 role);
void fn_1_53C4(M715_WORK *work, M715_PLAYER *player);
void fn_1_543C(M715_WORK *work, M715_PLAYER *player);
void fn_1_5508(M715_WORK *work, s32 answer);
void fn_1_5560(M715_WORK *work, M715_PLAYER *player);
void fn_1_56C0(M715_WORK *work, M715_PLAYER *player);
void fn_1_5740(M715_WORK *work, M715_PLAYER *player);
void fn_1_58AC(M715_WORK *work, M715_PLAYER *player);
void fn_1_593C(M715_WORK *work, M715_PLAYER *player);
void fn_1_598C(M715_WORK *work);
float fn_1_5FD8(float angle);
void fn_1_6030(float *time, HuVecF *pos, HuVecF *param, s32 num);
HuVecF fn_1_665C(float t, float *time, HuVecF *pos, HuVecF *param, s32 num);
float fn_1_6954(s32 a, s32 b);
float fn_1_69AC(s32 a, s32 b);
float fn_1_6A5C(s32 a, s32 b);
float fn_1_6AFC(s32 a, s32 b);
HuVecF fn_1_6BBC(float t, HuVecF *a, HuVecF *b);
void fn_1_6C34(M715_WORK *work);
s32 fn_1_7158(s32 seNo, s16 mdlId, s16 camNo);
s32 fn_1_72E8(s32 seNo, s16 mdlId, s16 camNo);
void fn_1_7530(M715_WORK *work);
void fn_1_78F8(M715_WORK *work, M715_COM *com);
s32 fn_1_7904(M715_WORK *work, M715_COM *com);
void fn_1_79B0(M715_WORK *work, M715_COM *com);
void fn_1_79BC(M715_WORK *work, M715_COM *com);

#endif
