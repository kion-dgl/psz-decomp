// FUN_overlay_29__02199138 - readable. matched: src/ov029/FUN_overlay_29__02199138.c
/* Acquire nearest Finjer target and publish it to the squad record if leader. */
#define OV_SELF_02199138
#include "psz_ov029.h"

void EnemyArca_FinjerAiAcquireTarget(EnemyArcaFinjerAi *ai)
{
    EnemyArcaFinjerActor *actor = OV_PTR(EnemyArcaFinjerActor *, ai->actor);
    ai->target_id = EnemyAI_FindNearestTarget(actor, &actor->pos);
    if (actor->is_leader == 1) {
        EnemyArcaNetRecord *rec = OV_PTR(EnemyArcaNetRecord *, NetRecordTable_FindByPair(OV_OFF_PTR(g_EnemyArca_FieldStateMgr, 116), actor->actor_id, 0));
        if (rec)
            rec->payload = ai->target_id;
    }
}
