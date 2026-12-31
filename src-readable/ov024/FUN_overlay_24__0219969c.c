// FUN_overlay_24__0219969c - readable. matched: src/ov024/FUN_overlay_24__0219969c.c
/* Set the squared minimum distance threshold on a Lion cone-query descriptor. */
#define OV_SELF_0219969C
#include "psz_ov024.h"

void EnemyGurhacia_ConeQuery_SetMinDist(EnemyGurhaciaConeQuery *query, int dist)
{
    query->min_dist_sq = OV024_FX_SQ(dist);
    query->flags |= 1u;
}
