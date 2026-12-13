// FUN_overlay_26__021991b4 - readable. matched: src/ov026/FUN_overlay_26__021991b4.c
/* Return 1 if target squared distance is within Reyhound circle/attack range. */
#define OV_SELF_021991B4
#define OV026_REYHOUND_RANGE_SCALAR
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_ReyhoundAiShouldCircle(void *ai_ctrl, int *dist_sq)
{
    if (OV026_CPP_TRUE(*dist_sq <= g_EnemyRioh_ReyhoundAttackRangeSq))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
