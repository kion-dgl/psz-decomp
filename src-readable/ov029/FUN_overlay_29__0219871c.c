// FUN_overlay_29__0219871c - readable. matched: src/ov029/FUN_overlay_29__0219871c.c
/* Return whether this Finjer is the squad leader and not confused. */
#define OV_SELF_0219871C
#include "psz_ov029.h"

int EnemyArca_FinjerIsActiveLeader(EnemyArcaStateBase *state)
{
    EnemyArcaFinjerActor *actor = OV_PTR(EnemyArcaFinjerActor *, state->actor);
    void *status_sub;
    if (actor->is_leader == 0)
        return 0;
    status_sub = actor->status_sub;
    if (status_sub == 0)
        return 0;
    return ActorSub_GetKind(status_sub) != ENEMY_ARCA_STATUS_CONFUSED;
}
