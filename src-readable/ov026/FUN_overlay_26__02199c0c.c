// FUN_overlay_26__02199c0c - readable. matched: src/ov026/FUN_overlay_26__02199c0c.c
/* Return 1 if the target delta length is within Hildegigas punch range. */
#define OV_SELF_02199C0C
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_HildegigasAiShouldPunch(void *ai_ctrl, const EnemyRiohVec3 *delta)
{
    int magnitude;
    G10_Vec3Length(&magnitude, delta);
    int in_range = OV_BOOL_TEST(magnitude <= g_EnemyRioh_HildegigasPunchRange);
    if (in_range)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
