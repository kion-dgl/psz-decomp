// FUN_overlay_29__02198c8c - readable. matched: src/ov029/FUN_overlay_29__02198c8c.c
/* Consume a pending squad leader command for a follower Finjer and queue its action. */
#define OV_SELF_02198C8C
#include "psz_ov029.h"

void EnemyArca_FinjerApplyLeaderOrder(EnemyArcaFinjerActor *actor)
{
    void *status_sub = actor->status_sub;
    void *registry;
    int action_mode, *cmd_slot;
    EnemyArcaNetRecord *rec, *leader_rec;
    EnemyArcaFinjerAi *ai;

    if (status_sub && ActorSub_GetKind(status_sub) == ENEMY_ARCA_STATUS_CONFUSED)
        return;
    registry = OV_OFF_PTR(g_EnemyArca_FieldStateMgr, 116);
    rec = OV_PTR(EnemyArcaNetRecord *, NetRecordTable_FindByPair(registry, actor->actor_id, 1));
    if (!rec)
        return;
    cmd_slot = &rec->payload;
    if (*cmd_slot == 0)
        return;
    switch (*cmd_slot) {
    case 1:
        action_mode = 1;
        break;
    case 2:
        action_mode = 3;
        break;
    default:
        return;
    }
    ai = OV_PTR(EnemyArcaFinjerAi *, actor->ai_ctrl);
    leader_rec = OV_PTR(EnemyArcaNetRecord *, NetRecordTable_FindNthByKey(registry, 0, 0));
    if (leader_rec && leader_rec->payload != ENEMY_ARCA_HANDLE_NONE)
        ai->target_id = leader_rec->payload;
    ai->next_action = action_mode;
    StageStateMachine_QueueDefault(ai);
    *cmd_slot = 0;
}
