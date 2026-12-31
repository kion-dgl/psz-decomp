// FUN_overlay_24__02199670 - readable. matched: src/ov024/FUN_overlay_24__02199670.c
/* Reset a Lion target cone-query descriptor to default sentinel values. */
#define OV_SELF_02199670
#include "psz_ov024.h"

void EnemyGurhacia_ConeQuery_Init(EnemyGurhaciaConeQuery *query)
{
    query->target = ENEMY_GURHACIA_HANDLE_NONE;
    query->min_dist_sq = 0;
    query->max_dist_sq = 0;
    query->position = g_EnemyGurhacia_ZeroVec3;
    query->yaw = 0;
    query->span = 0;
    query->flags = 0;
}
