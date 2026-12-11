#ifndef REL_M788DLL_H
#define REL_M788DLL_H

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

typedef struct M788_MIC_s M788_MIC;
typedef struct M788_CAM_s M788_CAM;
typedef struct M788_ENT_s M788_ENT;
typedef struct M788_OBJ_s M788_OBJ;
typedef struct M788_EFF_s M788_EFF;
typedef struct M788_FB_s M788_FB;
typedef struct M788_CELL_s M788_CELL;
typedef struct M788_BLK_s M788_BLK;
typedef struct M788_PLAYER_s M788_PLAYER;
typedef struct M788_WORK_s M788_WORK;
typedef s32 (*M788_MICFUNC)(struct M788_MIC_s *mic);
typedef void (*M788_SCOREFUNC)(s16 score);
typedef void (*M788_STEPFUNC)(void);
typedef void (*M788_OBJFUNC)(struct M788_OBJ_s *obj, s16 time);
typedef void (*M788_EFFFUNC)(struct M788_EFF_s *eff);
typedef s32 (*M788_BLKFUNC)(struct M788_BLK_s *blk, s16 time);
typedef u32 M788_MOTTBL[2];
typedef void (*M788_PFUNC)(struct M788_PLAYER_s *player);

struct M788_MIC_s {
    s16 unk0; // 0x0
    s16 ctxYes; // 0x2
    s16 ctxWords; // 0x4
    u16 resp; // 0x6
    float unk8; // 0x8
    M788_MICFUNC func; // 0xC
}; // M788_MIC size 0x10

struct M788_CAM_s {
    HuVecF pos; // 0x0
    HuVecF up; // 0xC
    HuVecF target; // 0x18
    float unk24; // 0x24
    float unk28; // 0x28
    float fov; // 0x2C
    float time; // 0x30
}; // M788_CAM size 0x34

struct M788_ENT_s {
    u8 unk0[0x2];
    s16 mdlId; // 0x2
    s32 no; // 0x4
    HuVecF pos; // 0x8
    HuVecF rot; // 0x14
}; // M788_ENT size 0x20

struct M788_OBJ_s {
    s8 f80 : 1;
    s8 f40 : 1;
    s8 f20 : 1;
    s8 f10 : 1;
    s8 f08 : 1;
    s8 f04 : 1;
    s8 f02 : 1;
    s8 f01 : 1; // 0x0
    u8 unk1[0x1];
    s16 mdlId; // 0x2
    float unk4; // 0x4
    float unk8; // 0x8
    float angle; // 0xC
    float unk10; // 0x10
    M788_OBJFUNC func; // 0x14
    float unk18; // 0x18
    float unk1C; // 0x1C
    float unk20; // 0x20
    HuVecF pos; // 0x24
    HuVecF dest; // 0x30
    HuVecF vis; // 0x3C
    HuVecF amp; // 0x48
    HuVecF rot; // 0x54
}; // M788_OBJ size 0x60

struct M788_EFF_s {
    s16 mdlId; // 0x0
    u8 unk2[0x2];
    float unk4; // 0x4
    HuVecF pos; // 0x8
    HuVecF rot; // 0x14
    M788_EFFFUNC func; // 0x20
}; // M788_EFF size 0x24

struct M788_FB_s {
    void* buf; // 0x0
    float tpLvl; // 0x4
    s32 w; // 0x8
    s32 h; // 0xC
    u8 unk10[0x8];
}; // M788_FB size 0x18

struct M788_CELL_s {
    s8 f80 : 1;
    s8 f40 : 1;
    s8 f20 : 1;
    s8 f10 : 1;
    s8 f08 : 1;
    s8 f04 : 1;
    s8 f02 : 1;
    s8 f01 : 1; // 0x0
    u8 unk1[0x3];
    s32 kind; // 0x4
    u8 unk8[0x4];
    u32 key; // 0xC
}; // M788_CELL size 0x10

struct M788_BLK_s {
    s8 unk0; // 0x0
    s8 unk1; // 0x1
    s8 active; // 0x2
    s8 unk3; // 0x3
    s8 unk4; // 0x4
    s8 unk5; // 0x5
    s8 unk6; // 0x6
    s8 unk7; // 0x7
    s32 unk8; // 0x8
    s16 unkC; // 0xC
    s16 mdlId; // 0xE
    s16 mot[3]; // 0x10
    u8 unk16[0x2];
    M788_FB* fb; // 0x18
    HuVecF pos; // 0x1C
    HuVecF rot; // 0x28
    float unk34; // 0x34
    float unk38; // 0x38
    float unk3C; // 0x3C
    float radius; // 0x40
    M788_MOTTBL* motTbl; // 0x44
    M788_BLKFUNC func; // 0x48
}; // M788_BLK size 0x4C

struct M788_PLAYER_s {
    s8 win; // 0x0
    u8 unk1[0x1];
    s8 mode; // 0x2
    s8 unk3; // 0x3
    s16 padNo; // 0x4
    s16 grpNo; // 0x6
    s16 com; // 0x8
    s16 comDif; // 0xA
    s16 charNo; // 0xC
    u8 unkE[0x2];
    s16 playerNo; // 0x10
    s16 mdlId; // 0x12
    s16 mot[4]; // 0x14
    s16 scoreGrp; // 0x1C
    s16 score; // 0x1E
    float unk20; // 0x20
    HuVecF pos; // 0x24
    HuVecF rot; // 0x30
    HuVecF unk3C; // 0x3C
    MGSCORE* scoreObj; // 0x48
    M788_SCOREFUNC scoreFunc; // 0x4C
    M788_PFUNC func; // 0x50
    M788_MOTTBL* motTbl; // 0x54
}; // M788_PLAYER size 0x58

struct M788_WORK_s {
    s8 f80 : 1;
    s8 f40 : 1;
    s8 f20 : 1;
    s8 f10 : 1;
    s8 f08 : 1;
    s8 f04 : 1;
    s8 f02 : 1;
    s8 f01 : 1; // 0x0
    s8 playerNo; // 0x1
    s8 mode; // 0x2
    u8 unk3[0x1];
    s16 mdlId[10]; // 0x4
    s16 winId; // 0x18
    s16 streamNo; // 0x1A
    u8 unk1C[0x4];
    float time; // 0x20
    u8 unk24[0x4];
    M788_MIC* mic; // 0x28
    M788_CAM cam; // 0x2C
    M788_ENT ent[9]; // 0x60
    M788_OBJ* obj[5]; // 0x180
    M788_PLAYER* player[4]; // 0x194
    M788_BLK* blk[18]; // 0x1A4
    M788_EFF* eff[2]; // 0x1EC
    M788_EFF* effB[4]; // 0x1F4
    MGTIMER* timer; // 0x204
    M788_STEPFUNC func; // 0x208
    OMOBJMAN* objman; // 0x20C
}; // M788_WORK size 0x210

void fn_1_A0(void);
void fn_1_144(void);
void fn_1_268(s16 mode, s16 frameNo);
void fn_1_384(s16 mode, s16 frameNo);
void fn_1_4FC(s16 mode, s16 frameNo);
void fn_1_560(void);
void fn_1_B1C(s16 mode, s16 frameNo);
void fn_1_B98(void);
void fn_1_C94(void);
void fn_1_11E8(s16 mode, s16 frameNo);
void fn_1_1244(s16 mode, s16 frameNo);
void fn_1_1780(s16 mode, s16 frameNo);
void fn_1_1860(s16 mode, s16 frameNo);
void fn_1_1864(s16 mode, s16 frameNo);
void fn_1_19B0(void);
void fn_1_1A48(M788_CAM *cam);
M788_CAM fn_1_1B44(u32 from, u32 to, float time);
s32 fn_1_1DC0(float time, u32 from, u32 to);
void fn_1_2A7C(void);
void fn_1_2B30(void);
void fn_1_2BFC(void);
void fn_1_2D0C(void);
void fn_1_2F1C(s16 time);
void fn_1_2FA8(u16 no);
void fn_1_3084(M788_OBJ *obj, s16 time);
s32 fn_1_3C0C(void);
void fn_1_3C94(void);
void fn_1_3E30(float t);
void fn_1_3E90(void);
void fn_1_4000(void);
void fn_1_42DC(void);
void fn_1_474C(void);
M788_PLAYER *fn_1_47F8(s16 no);
void fn_1_4C14(s32 time);
void fn_1_4EE8(s32 time);
void fn_1_522C(s32 time);
void fn_1_5644(void);
s32 fn_1_56F4(M788_PLAYER *player);
void fn_1_5D50(M788_PLAYER *player);
void fn_1_5FAC(M788_PLAYER *player);
void fn_1_6208(M788_PLAYER *player);
void fn_1_6468(M788_PLAYER *player);
void fn_1_66C4(void);
void fn_1_67BC(void);
void fn_1_6928(M788_BLK *blk);
void fn_1_6AD4(void);
void fn_1_6BC8(u8 no, M788_BLK *blk);
void fn_1_6C68(void);
void fn_1_6D08(void);
void fn_1_74B8(void);
void fn_1_770C(s32 no, u32 *list);
void fn_1_785C(void);
void fn_1_7C78(void);
void fn_1_8108(s16 time);
s32 fn_1_8578(void);
void fn_1_8A4C(void);
void fn_1_8A50(u32 dataNum, s32 no);
void fn_1_8BDC(void);
void fn_1_8C70(M788_EFF *eff);
void fn_1_8CE8(M788_EFF *eff);
void fn_1_8D5C(M788_EFF *eff);
void fn_1_8DD4(M788_EFF *eff);
void fn_1_8FD8(void);
void fn_1_9068(M788_EFF *eff);
void fn_1_90E0(M788_EFF *eff);
s32 fn_1_819C(M788_BLK *blk, s16 time);
void fn_1_8760(M788_BLK *blk, s16 time);
void fn_1_8E48(s32 no);
void fn_1_9154(void);
void fn_1_91E8(void);
void fn_1_9260(s16 score);
void fn_1_92C0(void);
void fn_1_9334(void);
void fn_1_9388(void);
s32 fn_1_9410(void);
void fn_1_9474(HUMC_RESPONSE *resp);
void fn_1_952C(HUMC_RESPONSE *resp);
void fn_1_9650(M788_MIC *mic);
void fn_1_9758(void);
void fn_1_97A8(s32 seNo, HuVecF *pos, s16 camBit);
void fn_1_B0EC(M788_BLK *blk);
void fn_1_B200(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
void fn_1_B584(M788_BLK *blk);
void fn_1_B608(M788_BLK *blk, float tp);
void fn_1_B660(s32 *list, s32 left, s32 right);

extern M788_WORK *lbl_1_bss_F8;
#define W lbl_1_bss_F8

#endif
