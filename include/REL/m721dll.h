#ifndef M721DLL_H
#define M721DLL_H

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
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"

typedef struct M721_COMTGT_s M721_COMTGT;
typedef struct M721_COM_s M721_COM;
typedef struct M721_PLAYER_s M721_PLAYER;
typedef struct M721_ITEM_s M721_ITEM;
typedef struct M721_BLOCK_s M721_BLOCK;
typedef struct M721_LANE_s M721_LANE;
typedef struct M721_HOLE_s M721_HOLE;
typedef struct M721_STAGE_s M721_STAGE;
typedef struct M721_SEQ_s M721_SEQ;
typedef struct M721_WORK_s M721_WORK;

struct M721_COMTGT_s {
    float dist; // 0x0
    float angle; // 0x4
}; // M721_COMTGT size 0x8

struct M721_COM_s {
    s32 type; // 0x0
    s32 dif; // 0x4
    M721_PLAYER* player; // 0x8
    HuVecF pos[4]; // 0xC
    float angle[4]; // 0x3C
    s32 wait; // 0x4C
    s32 count; // 0x50
    s32 unk54; // 0x54
    s32 unk58; // 0x58
    s32 unk5C; // 0x5C
    s32 mode; // 0x60
    s32 subMode; // 0x64
    s16 target; // 0x68
    u8 unk6A[0x2];
    M721_COMTGT item[24]; // 0x6C
    s16 itemNo[24]; // 0x12C
    s32 itemNum; // 0x15C
    float itemRange; // 0x160
    M721_COMTGT other[2]; // 0x164
    s32 otherNum; // 0x174
    float otherRange; // 0x178
    M721_COMTGT hole[3]; // 0x17C
    s32 holeNum; // 0x194
    float holeRange; // 0x198
    u16 edge; // 0x19C
    s16 list[17]; // 0x19E
    float dist[16]; // 0x1C0
    s32 num; // 0x200
    s32 stkX; // 0x204
    s32 stkY; // 0x208
    s32 btnDown; // 0x20C
    s32 btn; // 0x210
}; // M721_COM size 0x214

struct M721_PLAYER_s {
    MGPLAYER* mgPlayer; // 0x0
    s16 no; // 0x4
    s16 charNo; // 0x6
    s16 model; // 0x8
    s16 mot[6]; // 0xA
    u8 unk16[0x2];
    s32 padNo; // 0x18
    MGPLAYER_MODE_FUNC modeFunc; // 0x1C
    M721_COM* com; // 0x20
    s32 unk24; // 0x24
    s16 unk28; // 0x28
    u8 unk2A[0x2];
    s32 unk2C; // 0x2C
    s32 unk30; // 0x30
    HuVecF unk34; // 0x34
    HuVecF unk40; // 0x40
}; // M721_PLAYER size 0x4C

struct M721_ITEM_s {
    s16 no; // 0x0
    u8 unk2[0x2];
    MGACTOR* unk4; // 0x4
    MGACTOR* unk8; // 0x8
    s16 model[3]; // 0xC
    u8 unk12[0x2];
    M721_BLOCK* block; // 0x14
    u16 mode; // 0x18
    u16 unk1A; // 0x1A
    u16 unk1C; // 0x1C
    s16 unk1E; // 0x1E
    float unk20; // 0x20
    u16 unk24; // 0x24
    u8 unk26[0x2];
}; // M721_ITEM size 0x28

struct M721_BLOCK_s {
    u16 flag; // 0x0
    u16 no; // 0x2
    M721_LANE* lane; // 0x4
    s16 model[4]; // 0x8
    float ofs; // 0x10
    HuVecF pos; // 0x14
    u16 kind; // 0x20
    u16 timer; // 0x22
}; // M721_BLOCK size 0x24

struct M721_LANE_s {
    u16 no; // 0x0
    u8 unk2[0x2];
    HuVecF pos; // 0x4
    HuVecF ofs; // 0x10
    float speed; // 0x1C
    float dir; // 0x20
    float unk24; // 0x24
    M721_BLOCK* block[10]; // 0x28
    s32 unk50; // 0x50
}; // M721_LANE size 0x54

struct M721_HOLE_s {
    s16 no; // 0x0
    u8 unk2[0x2];
    HuVecF pos; // 0x4
}; // M721_HOLE size 0x10

struct M721_STAGE_s {
    M721_LANE lane[3]; // 0x0
    M721_BLOCK block[30]; // 0xFC
    M721_HOLE hole[3]; // 0x534
    s16 hookMode; // 0x564
    u8 unk566[0x2];
    s32 hookWait; // 0x568
    s16 hookMdl[3]; // 0x56C
    u8 unk572[0x2];
    HUPROCESS* hookProc; // 0x574
}; // M721_STAGE size 0x578

struct M721_SEQ_s {
    s32 time; // 0x0
    s32 mode; // 0x4
    s32 mode2; // 0x8
    s32 unkC; // 0xC
    HuVecF rot[4]; // 0x10
}; // M721_SEQ size 0x40

struct M721_WORK_s {
    OMOBJMAN* objman; // 0x0
    M721_PLAYER player[4]; // 0x4
    M721_PLAYER* mainPlayer; // 0x134
    M721_PLAYER* other[3]; // 0x138
    M721_ITEM item[24]; // 0x144
    M721_STAGE stage; // 0x504
    M721_SEQ seq; // 0xA7C
    M721_COM com[4]; // 0xABC
    s32 unk130C; // 0x130C
    s16 light; // 0x1310
    u8 unk1312[0x2];
    HuVecF lightPos; // 0x1314
    HuVecF lightDir; // 0x1320
    GXColor lightCol; // 0x132C
    OM_CAMERA_VIEW cam; // 0x1330
    s16 model[12]; // 0x134C
    u8 unk1364[0x30];
    s16 jointMot[4]; // 0x1394
    s16 colMdl[3]; // 0x139C
    u8 unk13A2[0x2];
}; // M721_WORK size 0x13A4

extern M721_WORK lbl_1_bss_8;

#endif
