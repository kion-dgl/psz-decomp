// FUN_overlay_22__0219edd8 - readable. matched: src/ov022/FUN_overlay_22__0219edd8.c
/* Exit the combined Humilias phase by resetting all three sub-actors to state 0. */
#define OV_SELF_0219EDD8
#include "psz_ov022.h"

void BossMech_PhaseCombinedExit(unsigned int *p)
{
    void **child=OV_PTR(void **, p[2]);
    if(child) {
        BossMech_ChaosSetState(child[14],0,0);
        BossMech_MobiusSetState(child[13],0,0);
        BossMech_CoreSetState(child[12],0,0);
    }
}
