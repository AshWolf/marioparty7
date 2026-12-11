# Minigame log

One row per minigame. Cost is the Claude Duet credit used for that minigame (filled in
from the coordinator's numbers; blank until known).

| Minigame | Functions matched/total | Time | Cost | Notes |
|---|---|---|---|---|
| m778Dll (rollbar) | 30/30 | (earlier run) |  | First REL; headers ported from MP6/MP5 |
| m785Dll (mic words) | 47/48 | one long session (incl. redoing 10 functions after a bad splice) | ~$16 (incl. first-time setup) | fn_1_156C (0x268C, main loop) left NonMatching at 96.8%: only register numbering differs; main.c stays NonMatching, .data/.bss order not done |
