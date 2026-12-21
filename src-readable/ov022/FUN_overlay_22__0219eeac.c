// FUN_overlay_22__0219eeac - readable. matched: src/ov022/FUN_overlay_22__0219eeac.c
/* Exit the split phase by resetting all three sub-actors to state 0. */
#define OV_SELF_0219EEAC
#include "psz_ov022.h"

void BossMech_PhaseSplitExit(unsigned int *p)
{
    void **child=OV_PTR(void **, p[2]);
    if(child) {
        BossMech_ChaosSetState(child[14],0,0);
        BossMech_MobiusSetState(child[13],0,0);
        BossMech_CoreSetState(child[12],0,0);
    }
}
