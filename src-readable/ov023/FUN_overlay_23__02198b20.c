// FUN_overlay_23__02198b20 - readable. matched: src/ov023/FUN_overlay_23__02198b20.c
/* Count down the Rappy idle timer and transition into walking. */
#define OV_SELF_02198B20
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_RappyRoamTickIdle(int *state_obj)
{
    state_obj[4] -= G8EnemyActor_GetSpeed(OV_VPTR(state_obj[1]));
    int is_expired = OV_BOOL_TEST(state_obj[4] <= g_EnemyTower_ZeroFx);
    if (is_expired)
        EnemyTower_RappyRoamStartWalk(state_obj);
}

#ifdef __cplusplus
}
#endif
