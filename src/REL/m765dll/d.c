#include "REL/nomath.h"
#include "REL/m765dll.h"

void fn_1_7060(M765_STAGE *stage)
{
    s32 i;
    Hu3DModelKill(stage->mdlId42);
    Hu3DModelKill(stage->mdlId38);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(stage->mdlId3A[i]);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(stage->mdlId3E[i]);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelKill(stage->mdlId32[i]);
    }
    Hu3DModelKill(stage->mdlId30);
    for (i = 0; i < 10; i++) {
        Hu3DModelKill(stage->mdlId1C[i]);
    }
    Hu3DModelKill(stage->mdlId1A);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(stage->mdlId16[i]);
        Hu3DModelKill(stage->mdlId10[i]);
    }
    for (i = 0; i < 7; i++) {
        Hu3DMotionKill(stage->motId[i]);
    }
    Hu3DModelKill(stage->mdlId44);
    Hu3DModelKill(stage->mdlIdC);
    Hu3DModelKill(stage->mdlIdA);
    Hu3DModelKill(stage->mdlId8);
    Hu3DModelKill(stage->mdlId6);
    Hu3DModelKill(stage->mdlId4);
    memset(stage, 0, sizeof(M765_STAGE));
}

void fn_1_71D8(M765_STAGE *stage)
{
    M765_WORK *work = stage->work;
    M765_CAMERA *camera = &work->camera;
    M765_EFFECT *effect = &work->effect;
    PSMTXCopy(Hu3DData[stage->mdlId10[0]].mtx, Hu3DData[stage->mdlId16[0]].mtx);
    PSMTXCopy(Hu3DData[stage->mdlId10[1]].mtx, Hu3DData[stage->mdlId16[1]].mtx);
}
