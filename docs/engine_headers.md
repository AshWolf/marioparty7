# Engine headers

The headers in `include/game` and the support headers next to them (`humath.h`,
`msm*.h`, `gsapi.h`, `musyx/`, the libc and zlib headers) are ported from the
other mariopartyrd decomps, all CC0 1.0:

| Source | Commit | What came from it |
| --- | --- | --- |
| [mariopartyrd/marioparty6](https://github.com/mariopartyrd/marioparty6) | a56adea | All 41 engine headers in `include/game`, `humath.h`, `msm*.h`, `gsapi.h`, `musyx/`, libc and zlib headers, `dolphin/mic.h`, `dolphin/m2s.h` |
| [mariopartyrd/marioparty5](https://github.com/mariopartyrd/marioparty5) | 721f6ce | `game/mg/*.h` (actor, collision, score, sequence and timer managers), `game/saveload.h`, `game/sreset.h` |
| [mariopartyrd/marioparty4](https://github.com/mariopartyrd/marioparty4) | 5b01c79 | Layout of `game/mapspace.h` and the `SLFile*` signatures |

## Why Mario Party 6

Mario Party 7's engine is closest to Mario Party 6's. Of the functions each
game's headers declare, the share that exists in our `symbols.txt` under the
same name, and the share of those with exactly the same code size:

| Headers from | Declared | In Mario Party 7 | Same size |
| --- | --- | --- | --- |
| Mario Party 6 | 996 | 898 | 826 |
| Mario Party 5 | 891 | 820 | 542 |
| Mario Party 4 | 808 | 724 | 400 |

Mario Party 6 has no headers for the minigame managers, save/load or soft
reset yet, so those come from Mario Party 5.

## Adapting to Mario Party 7

Function names follow `config/GP7E01/symbols.txt`. Where Mario Party 7's
symbols use another name, the rename pairs the two functions by position in
the same object file and identical code size (for example `GameMes*` ->
`GMes*`). Declarations with no Mario Party 7 name are kept, with a comment.

## How it was checked

`python tools/check_headers.py` compiles each header alone, and all of them
together, with clang for 32-bit big-endian PowerPC (Metrowerks inline asm
stripped). All headers pass. With the same setup, `sizeof` of 170 `extern`
objects declared in the headers matches their size in `symbols.txt`; 7 don't
(below). This was not built with the Metrowerks compiler, and nothing has been
checked for matching.

## Still to do

### Needs the game files

- `include/datadir_table.h` is empty. Run
  `python tools/gen_datadir_table.py orig/GP7E01/files/data` once the disc is
  extracted (main.dol's table expects 270 entries).
- `include/messdir_table.h` is empty and has to be filled in by hand; the
  `datanum/` and `messnum/` headers that `charman.h`, `gamemes.h` and
  `mg/score.h` used are commented out until then.
- `include/ovl_table.h` lists the 129 RELs in sorted order. That order is
  inferred from Mario Party 6 and the size of `_ovltbl`; check it, and the case
  of each name, against main.dol before matching `game/ovllist.c`.

### Struct sizes that don't match yet

| Object | Headers | Mario Party 7 |
| --- | --- | --- |
| `GwCommon` (and `GwCommonBackup`, `GwCommonOrig`) | 0x5D0 | 0xB48 |
| `GwSystem` | 0x2C0 | 0x2C8 |
| `MgModePlayNum` | 1 | 2 (may be `s16`) |

`curFileInfo` also shows 0x14 vs 0x20, but that is padding before the
32-byte-aligned `saveBuf`. `CharDataDirTbl` is declared without dimensions
(0x1A4 bytes in Mario Party 7).

`GW_PLAYER` is now 0x110 bytes, but only by 8 bytes of padding (`unk108`) at
the end: where Mario Party 7 really adds them is still unknown. The s16 at 0x32
(`starMax` in Mario Party 6) is named `unk32`, since m778 sets it to 10 for
minigame winners.

### Named functions with no prototype yet

These are named in `symbols.txt` but no header declares them (signatures not
known yet, or internal to their library):

```
game/actman.c: MgActorColCodeSet MgActorColMaskGet MgActorColMaskSet MgActorColNormalSet MgActorGravitySet MgActorModeSet MgActorPosGet MgActorPosSetHit MgActorPosSetRaw MgActorPushSet MgActorRotYGet MgActorRotYSet MgActorVecChaseAlways MgActorVelSet MgActorVelYSet MgPlayerColDisable MgPlayerHitModeSet
game/audio.c: HuAudSndCommonGrpSet HuAudStreamFadeOut HuAudStreamPauseOff HuAudStreamPauseOn HuAudStreamPlay HuAudStreamVolSet
game/data.c: HuDataDVDDirClose HuDataDVDDirFileRead HuDataDVDDirOpen HuDataDirCloseAll
game/dvd.c: HuDvdDataReadWait
game/esprite.c: espPosGet
game/fault.c: OSPanic
game/gamemes.c: GMesStrCopy MgScoreBoxCharColorSet MgScoreBoxCreateRound
game/gamework.c: GWMgCustomGet GWMgCustomReset GWMgCustomSet
game/hsfanim.c: Hu3DAnimSet
game/hsfdraw.c: Hu3DModelImmDraw Hu3DModelImmDrawEnd Hu3DModelImmDrawInit objJoint objMap objNull objReplica objRoot
game/hsfman.c: Hu3DBloomCreate Hu3DBloomFadeSet Hu3DBloomPowerSet Hu3DBloomSet Hu3DCameraReflectCreate Hu3DCameraReflectKill Hu3DModelShadowMapReset
game/hsfmotion.c: Hu3DMotionTimingHookReset
game/main.c: HuLoadProcStart main
game/mgscore.c: MgScoreSpeedSet MgScoreUnitSet MgScoreValueIntGet MgScoreValueIntSet MgScoreValueNowSet
game/mic.c: HuMCListenerCreate HuMCListenerKill HuMCThreadPriSet heap_Alloc heap_Calloc heap_Close heap_Free heap_Open heap_Realloc
game/objmain.c: omMain omMasterInit
game/objsub.c: omPadDisableChk
game/process.c: HuPrcChildCreate HuPrcCreate HuPrcDestructorSet HuPrcDestructorSet2
game/saveload.c: SLSaveBoardEnd SLSaveBoardTurn SLSaveCheck SLSaveLanguageGet SLSaveMode
game/seqman.c: MgSeq8PWinSet MgSeqFrameNoSet MgSeqTimerKill
game/sprman.c: HuSpr3DColorReset HuSprAnimNoSet HuSprAnimNoSetPause HuSprAttrGet
game/sprput.c: HuSprTexLoad
game/sreset.c: HuDvdErrDispIntFunc
game/window.c: HuWinCR HuWinPauseSet
libhu/setvf.c: HuSetVecF
libhu/subvf.c: HuSubVecF
msm/msmfio.c: msmFioClose msmFioInit msmFioOpen msmFioRead
msm/msmmem.c: msmMemAlloc msmMemFree msmMemInit
msm/msmmus.c: msmMusFdoutEnd msmMusInit msmMusPeriodicProc
msm/msmse.c: msmSeInit msmSePeriodicProc msmSePeriodicProc2 msmSeSetMasterVolume
msm/msmstream.c: msmStreamAmemAlloc msmStreamAmemFree msmStreamInit msmStreamPeriodicProc msmStreamSetMasterVolume msmStreamSetOutputMode msmStreamSetParam
msm/msmsys.c: msmSysCheckBaseGroup msmSysCheckInit msmSysCheckLoadGroupID msmSysDelGroup msmSysGetGroupDataPtr msmSysGetOutputMode msmSysIrqDisable msmSysIrqEnable msmSysLoadGroupBase msmSysRegularProc msmSysSetAux
```

Signature work for the minigame side (`actman`, `mgscore`, `seqman`, `gamemes`)
is the most useful next step, since minigame code calls those directly.
