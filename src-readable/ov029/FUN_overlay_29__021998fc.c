// FUN_overlay_29__021998fc - readable. matched: src/ov029/FUN_overlay_29__021998fc.c
/* Acquire nearest target for Korse or Akorse, falling back to enemy search if confused. */
#define OV_SELF_021998FC
#include "psz_ov029.h"

void EnemyArca_KorseAiAcquireTarget(EnemyArcaKorseAi *ai)
{
    EnemyArcaKorseActor *actor = OV_PTR(EnemyArcaKorseActor *, ai->actor);
    int target_id = PartyMgr_FindNearestMember(&actor->pos);
    if (actor->status_sub && ActorSub_GetKind(actor->status_sub) == ENEMY_ARCA_STATUS_CONFUSED) {
        EnemyArcaVec3 origin = actor->pos;
        target_id = EnemyAI_FindNearestTarget(actor, &origin);
    }
    if (actor->is_leader == 1)
        g_EnemyArca_KorseSquadState[1] = target_id;
    else
        ai->local_target_id = target_id;
}
