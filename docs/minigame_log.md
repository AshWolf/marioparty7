# Minigame log

One row per minigame. Cost is the Claude Duet credit used for that minigame (filled in
from the coordinator's numbers; blank until known).

| Minigame | Functions matched/total | Time | Cost | Notes |
|---|---|---|---|---|
| m778Dll (rollbar) | 30/30 | (earlier run) |  | First REL; headers ported from MP6/MP5 |
| m785Dll (mic words) | 47/48 | one long session (incl. redoing 10 functions after a bad splice) | ~$16 (incl. first-time setup) | fn_1_156C (0x268C, main loop) left NonMatching at 96.8%: only register numbering differs; main.c stays NonMatching, .data/.bss order not done |
| m705dll | 43/43 | about one session | ~$13 | Every main.c function matches; main.c stays NonMatching because .data (0x38C), .bss order and one .rodata quirk aren't done: the target keeps a second 10.0f literal for fn_1_2E70 and a zero word at 0x44 that our build pools away (see playbook) |
| m707Dll | 49/51 | about one session | ~$13 | Split into 6 files (main, camera, stage, ball, player, group) found from duplicate .rodata constants; camera/stage/ball/group are Matching. main.c (fn_1_79C, add operand order) and player.c (fn_1_45AC, switch with no beq) stay NonMatching |
| m757dll | 39/39 | about one session | ~$11 | 2 files (main, game); both Matching. Inline pan/vol sound helpers, sqrtf without math.h statics. Added tools/permute.py and fdiff -r |
| m789Dll | 59/59 | about two sessions | ~$25 | 7 files (main, player, camera, stage, light, prop, effect); all Matching. First REL with optimized (-O4,p) files: main/player/prop/effect. See the playbook section "Optimized files" |
| m746dll | 41/42 | about two sessions | ~$11 | 2 files (main, game). main.c Matching; game.c stays NonMatching: fn_1_1FB4 (0x1A74, player update) has identical instructions but different volatile registers (r3-r7, r0) in scattered spots. game.c data also left: a zero .rodata word at 0x144 and symbol-size/padding differences in .data/.bss |
| m715dll | 72/74 | about two sessions | ~$14 | 1 file (main), NonMatching. Built with `-inline auto` (many emitted+inlined helpers). fn_1_164 and fn_1_6D8 (camera lerp in two seq modes) left: struct return goes through a temp in the target. .rodata/.data/.bss order not done |
| m780Dll | 50/51 | about two sessions | ~$15 | 2 files (main, sub), both `-inline auto`. main.c Matching (42/42, sections byte-identical). sub.c NonMatching: fn_1_7274 (rain draw hook) has frsp before plain float locals stored to the GX FIFO. Header fixes: MgScoreValueSet takes float, MgSeq8PWinSet returns u16 |
| m760dll | 42/46 | about two sessions | ~$11 | 1 file (main), NonMatching. Left: fn_1_6474 (0x15AC, COM AI, float temps spilled vs kept in f18/f19), fn_1_47C4 (scratch registers only), fn_1_33C0 (pointer local register order), fn_1_18B4 (r28/r29 swap). Header: MgActorPosSetRaw, MgActorVelYSet, MgActorVecChaseAlways, MgActorRotYSet |
| m710Dll | 51/57 | about three sessions | ~$13 | 6 files (main, group, effect, sub, stage, prop), main/group `-inline auto`. effect, sub, stage Matching. main.c 33/36: fn_1_EBC (game loop), fn_1_2528 (big player update) left, fn_1_16EC one register swap (r26/r27). group.c 6/8, prop.c 2/3 (fn_1_7544). M710_PLAYER/ITEM/PROP/STAGE structs moved to the header. fchk now rebuilds before checking |
| m703Dll | 43/44 | about three sessions | ~$13 | 2 files (main, frame). frame.c Matching; main.c 33/34 NonMatching, only fn_1_5FC (COM input, two ternary temps r21/r22 swapped). main.c .data/.bss/.rodata byte-identical apart from end padding. Header: Hu3DBloomSet/PowerSet/FadeSet, MgActor pos/vel/gravity/mode prototypes, MgSeqFrameNoSet |
| m762dll | 40/41 | about three sessions | pending | 1 file (main), NonMatching. Only fn_1_6348 left (0x2EF8, COM AI with route tables, not written). .data/.bss byte-identical; .rodata differs only by 6348's constants and padding. Header: MgPlayerCreate camBit u16. fdiff -s ignores stack offsets |
