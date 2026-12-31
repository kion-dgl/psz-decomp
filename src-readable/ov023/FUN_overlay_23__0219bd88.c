// FUN_overlay_23__0219bd88 - readable. matched: src/ov023/FUN_overlay_23__0219bd88.c
/* Check whether Mother has a pending stance change to apply. */
#define OV_SELF_0219BD88
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyTower_MotherHasPendingStance(unsigned int *ai_host)
{
    unsigned int next_stance = ai_host[28];
    int has_pending = OV_BOOL_TEST(next_stance != ENEMY_TOWER_HANDLE_NONE);

    if (has_pending && ai_host[26] != next_stance)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
