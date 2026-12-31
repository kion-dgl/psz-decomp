// FUN_overlay_24__021996c8 - readable. matched: src/ov024/FUN_overlay_24__021996c8.c
/* Set the squared maximum distance threshold on a Lion cone-query descriptor. */
#define OV_SELF_021996C8
#include "psz_ov024.h"

void EnemyGurhacia_ConeQuery_SetMaxDist(EnemyGurhaciaConeQuery *query, int dist)
{
    query->max_dist_sq = OV024_FX_SQ(dist);
    query->flags |= 2u;
}
