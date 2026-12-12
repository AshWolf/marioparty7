#ifndef M765DLL_H
#define M765DLL_H

#include "math.h"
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

typedef struct M765_PLAYER_s M765_PLAYER;
typedef struct M765_WORK_s M765_WORK;

struct M765_PLAYER_s {
    M765_WORK *work; // 0x0
    u8 unk4[0xC];
    struct MgPlayer_s *mgPlayer; // 0x10
    u8 unk14[0x68];
    s32 unk7C; // 0x7C
    u8 unk80[0xC];
    s32 unk8C; // 0x8C
    s32 unk90; // 0x90
    u8 unk94[0x50];
}; // M765_PLAYER size 0xE4

struct M765_WORK_s {
    OMOBJMAN *objman; // 0x0
    u8 unk4[0x4];
    s16 mode; // 0x8
    u8 unkA[0x2];
    s32 unkC; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 unk14; // 0x14
    s32 mesId; // 0x18
    s32 bgmNo; // 0x1C
    u8 unk20[0x8];
    M765_PLAYER player[4]; // 0x28
    u8 effect[0x13A8]; // 0x3B8
    u8 stage[0x104]; // 0x1760
    s32 unk1864; // 0x1864
    u8 unk1868[0xE4];
}; // M765_WORK size 0x194C

extern M765_WORK *lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;

s32 fn_1_5DC(int seNo);
void fn_1_604(int seNo);
void fn_1_62C(int seNo, s32 speed);
void fn_1_65C(int seNo, s16 pan);
void fn_1_68C(int seNo, s16 vol);
void fn_1_6BC(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
s32 fn_1_714(s16 streamId);
void fn_1_73C(s32 streamNo, s32 speed);
void fn_1_76C(void);
s32 fn_1_78C(s16 streamId);
s32 fn_1_7B4(s16 streamId);
s32 fn_1_7DC(s16 streamId, s16 chanNo);
void fn_1_80C(int seNo, HuVecF *pos, s32 vol, s32 pan);

void fn_1_9B4(M765_WORK *work, OMOBJMAN *objman);
void fn_1_D4C(M765_WORK *work);
s32 fn_1_DF4(M765_WORK *work, s32 arg1);
void fn_1_98FC(M765_PLAYER *player, s32 arg1, s32 arg2);
void fn_1_B928(M765_WORK *work);
s32 fn_1_BD0C(M765_WORK *work);
void fn_1_C464(M765_WORK *work);
s32 fn_1_C554(M765_WORK *work);

#endif
