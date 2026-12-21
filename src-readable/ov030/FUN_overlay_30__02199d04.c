// FUN_overlay_30__02199d04 - readable. matched: src/ov030/FUN_overlay_30__02199d04.c
/* Set the minimum squared fixed-point distance on a Phobos range-cone query. */
#define OV_SELF_02199D04
#include "psz_ov030.h"

void EnemyShrine_PhobosConeQuerySetMinDist(EnemyShrineConeQuery *cone, int dist_fx)
{
    cone->min_dist_sq = OV030_FX_SQ_U32(dist_fx);
    cone->flags |= 1u;
}
