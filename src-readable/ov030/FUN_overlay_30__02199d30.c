// FUN_overlay_30__02199d30 - readable. matched: src/ov030/FUN_overlay_30__02199d30.c
/* Set the maximum squared fixed-point distance on a Phobos range-cone query. */
#define OV_SELF_02199D30
#include "psz_ov030.h"

void EnemyShrine_PhobosConeQuerySetMaxDist(EnemyShrineConeQuery *cone, int dist_fx)
{
    cone->max_dist_sq = OV030_FX_SQ_U32(dist_fx);
    cone->flags |= 2u;
}
