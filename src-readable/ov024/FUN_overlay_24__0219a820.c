// FUN_overlay_24__0219a820 - readable. matched: src/ov024/FUN_overlay_24__0219a820.c
/* Return 1 on Hard/Super difficulty when the target distance is in spit range and RNG passes. */
#define OV_SELF_0219A820
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyGurhacia_LizardAi_CanSpitTarget(EnemyGurhaciaLizardAi *ai_ctrl, const int *dist_ptr)
{
    if (OV024_IS_ZERO_TEST(StageQuest_GetDifficulty(ai_ctrl->actor)))
        return 0;
    int dist = *dist_ptr;
    if (OV_BOOL_TEST(dist > g_EnemyGurhacia_LizardParams[3]))
        return 0;
    if (OV_BOOL_TEST(dist < g_EnemyGurhacia_LizardParams[4]))
        return 0;
    if (StageActor_RandRange(ai_ctrl->actor, 5) == 0)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
