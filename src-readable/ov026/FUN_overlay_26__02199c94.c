// FUN_overlay_26__02199c94 - readable. matched: src/ov026/FUN_overlay_26__02199c94.c
/* Return 1 if a non-base Hildegigas variant should perform its mid-range leap attack. */
#define OV_SELF_02199C94
#define OV026_HILDEGIGAS_RANGE_CFG
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_HildegigasAiShouldLeap(EnemyRiohHildegigasAi *ai_ctrl, const EnemyRiohVec3 *delta)
{
    EnemyRiohGorillaActor *actor = OV_PTR(EnemyRiohGorillaActor *, ai_ctrl->actor);
    int dist_len;
    int is_base_variant = OV_BOOL_TEST(actor->variant == 0);
    if (is_base_variant == 1)
        return 0;
    G10_Vec3Length(&dist_len, delta);
    int out_of_range = OV_BOOL_TEST(dist_len > g_EnemyRioh_HildegigasPunchRange.leap_range);
    if (out_of_range)
        return 0;
    return StageActor_RandRange(actor, 10) < 1;
}

#ifdef __cplusplus
}
#endif
