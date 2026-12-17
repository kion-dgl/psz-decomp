// FUN_overlay_26__0219aa08 - readable. matched: src/ov026/FUN_overlay_26__0219aa08.c
/* Return 1 if Stagg has not attacked yet and target is within melee range, arming evade counter. */
#define OV_SELF_0219AA08
#define OV026_STAGG_RANGE_SCALAR
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_StaggAiShouldMelee(EnemyRiohStaggAi *ai_ctrl, int *dist_sq)
{
    if (ai_ctrl->attacked_flag == 1)
        return 0;
    int out_of_range = OV_BOOL_TEST(*dist_sq > g_EnemyRioh_StaggRangeTable);
    if (out_of_range)
        return 0;
    ai_ctrl->attacked_flag = 1;
    ai_ctrl->evade_count = 0;
    return 1;
}

#ifdef __cplusplus
}
#endif
