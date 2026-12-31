// FUN_overlay_21__0219c364 - readable. matched: src/ov021/FUN_overlay_21__0219c364.c
/* Initialize thrust attack timers, reset target vectors, and start the thrust track. */
#define OV_SELF_0219C364
#include "psz_ov021.h"

void BossOctoDiablo_TentState05ThrustEnter(int *state)
{
    int *controller = OV_PTR(int *, state[2]);
    int *owner = OV_PTR(int *, state[1]);
    state[3] = controller[10];
    state[4] = controller[2];
    OV021_VECARR_AT(state, 28) = OV021_ZERO_VEC_ARR;
    OV021_VECARR_AT(state, 40) = OV021_ZERO_VEC_ARR;
    state[14] = 0;
    StageEvent_StartTrack(owner, state[3], OV021_INT_ELEM(g_BossOctoDiablo_StaticParam_021a0044, state[4]), 4096, 10);
}
