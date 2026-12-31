// FUN_overlay_26__0219aa3c - readable. matched: src/ov026/FUN_overlay_26__0219aa3c.c
/* Return 1 on higher quest difficulty if target is in ranged band and 1-in-5 roll succeeds. */
#define OV_SELF_0219AA3C
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_StaggAiShouldRanged(EnemyRiohStaggAi *ai_ctrl, int *dist_sq)
{
    if (OV026_CPP_IS_ZERO(StageQuest_GetDifficulty(ai_ctrl->actor)))
        return 0;
    int dist_val = *dist_sq;
    if (OV026_CPP_TRUE(dist_val > g_EnemyRioh_StaggRangeTable[2]))
        return 0;
    if (OV026_CPP_TRUE(dist_val < g_EnemyRioh_StaggRangeTable[3]))
        return 0;
    if (StageActor_RandRange(ai_ctrl->actor, 5) == 0)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
