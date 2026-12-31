// FUN_overlay_22__0219edac - readable. matched: src/ov022/FUN_overlay_22__0219edac.c
/* Enter the combined Humilias phase by hiding Mobius/Chaos and activating Core. */
#define OV_SELF_0219EDAC
#include "psz_ov022.h"

void BossMech_PhaseCombinedEnter(unsigned int *p)
{
    void **child=OV_PTR(void **, p[2]);
    if(child) {
        BossMech_ChaosSetState(child[14],2,0);
        BossMech_MobiusSetState(child[13],2,0);
        BossMech_CoreSetState(child[12],2,0);
    }
}
