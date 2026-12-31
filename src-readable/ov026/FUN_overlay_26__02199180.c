// FUN_overlay_26__02199180 - readable. matched: src/ov026/FUN_overlay_26__02199180.c
/* Return 1 if target is within Reyhound lunge range and random 1-in-3 roll succeeds. */
#define OV_SELF_02199180
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_ReyhoundAiShouldLunge(EnemyRiohReyhoundAi *ai_ctrl, int *dist_sq)
{
    if (OV026_CPP_TRUE(*dist_sq > g_EnemyRioh_ReyhoundAttackRangeSq[0]))
        return 0;
    if (StageActor_RandRange(ai_ctrl->actor, 3) == 0)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
