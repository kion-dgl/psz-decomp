// FUN_overlay_30__02199cd8 - readable. matched: src/ov030/FUN_overlay_30__02199cd8.c
/* Initialize a Phobos range-cone query struct to default sentinel values. */
#define OV_SELF_02199CD8
#include "psz_ov030.h"

void EnemyShrine_PhobosConeQueryInit(EnemyShrineConeQuery *cone)
{
    cone->target_id = ENEMY_SHRINE_HANDLE_NONE;
    cone->min_dist_sq = 0;
    cone->max_dist_sq = 0;
    cone->origin = g_EnemyShrine_ZeroVec;
    cone->yaw = 0;
    cone->half_angle = 0;
    cone->flags = 0;
}
