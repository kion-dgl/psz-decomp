// FUN_overlay_24__0219ba24 - readable. matched: src/ov024/FUN_overlay_24__0219ba24.c
/* Return 1 if target squared distance is within Hyena attack range and a 1-in-2 roll passes. */
#define OV_SELF_0219BA24
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyGurhacia_HyenaAi_CanLungeTarget(EnemyGurhaciaHyenaAi *ai_ctrl, const int *dist_sq_ptr)
{
    if (OV_BOOL_TEST(*dist_sq_ptr > g_EnemyGurhacia_HyenaAttackRangeSq[0]))
        return 0;
    if (StageActor_RandRange(ai_ctrl->actor, 2) == 0)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
