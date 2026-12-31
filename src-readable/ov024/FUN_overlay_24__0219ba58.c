// FUN_overlay_24__0219ba58 - readable. matched: src/ov024/FUN_overlay_24__0219ba58.c
/* Return 1 if the target squared distance is within the Hyena strafe range threshold. */
#define OV_SELF_0219BA58
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyGurhacia_HyenaAi_CanStrafeTarget(void *unused_ai, const int *dist_sq_ptr)
{
    if (OV_BOOL_TEST(*dist_sq_ptr <= g_EnemyGurhacia_HyenaAttackRangeSq[0]))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
