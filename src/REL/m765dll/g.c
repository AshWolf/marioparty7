#include "REL/nomath.h"
#include "REL/m765dll.h"

void fn_1_A2B0(M765_CPU *cpu)
{
    Hu3DModelKill(cpu->mdlId3);
    Hu3DModelKill(cpu->mdlId2);
    Hu3DModelKill(cpu->mdlId1);
    Hu3DModelKill(cpu->mdlId0);
    memset(cpu, 0, sizeof(M765_CPU));
}
