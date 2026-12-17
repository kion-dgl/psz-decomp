// FUN_overlay_29__021988b0 - readable. matched: src/ov029/FUN_overlay_29__021988b0.c
/* Poll Finjer leader order synchronization when the actor is a follower. */
#define OV_SELF_021988B0
#include "psz_ov029.h"

void EnemyArca_FinjerOnSyncOrder(EnemyArcaFinjerActor *actor, int selector)
{
    if (selector == 0 && actor->is_leader == 0)
        EnemyArca_FinjerApplyLeaderOrder(actor);
}
