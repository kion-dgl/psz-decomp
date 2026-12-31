// FUN_overlay_26__0219aaa0 - readable. matched: src/ov026/FUN_overlay_26__0219aaa0.c
/* Return 1 if Stagg should continue evading (up to 5 cycles within evade range). */
#define OV_SELF_0219AAA0
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_StaggAiShouldEvade(EnemyRiohStaggAi *ai_ctrl, int *dist_sq)
{
    if (ai_ctrl->evade_count > 5) {
        ai_ctrl->attacked_flag = 0;
        ai_ctrl->evade_count = 0;
        return 0;
    }
    int over = OV_BOOL_TEST(*dist_sq > g_EnemyRioh_StaggRangeTable[1]);
    if (over) {
        ai_ctrl->attacked_flag = 0;
        ai_ctrl->evade_count = 0;
        return 0;
    }
    ai_ctrl->evade_count++;
    return 1;
}

#ifdef __cplusplus
}
#endif
