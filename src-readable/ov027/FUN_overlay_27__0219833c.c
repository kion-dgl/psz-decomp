// FUN_overlay_27__0219833c - readable. matched: src/ov027/FUN_overlay_27__0219833c.c
/* Update the Armadillo AI state machine: patrol, curl-up, roll/bounce attack, and uncurl. */
#define OV_SELF_0219833C
#include "psz_ov027.h"

void EnemyMakara_ArmadilloAiUpdate(EnemyMakaraArmadilloAi *ai)
{
    int delta, rand_val, cooldown;
    EnemyMakaraActorBase *actor;
    void *action_pool;
    void *current;
    EnemyMakara_ArmadilloAiRefreshTarget(ai);
    actor = OV_PTR(EnemyMakaraActorBase *, ai->actor);
    delta = G8EnemyActor_GetSpeed(actor);
    action_pool = OV_OFF_PTR(g_EnemyMakara_EnemyPoolMgr, 0x74);
    ai->attack_cooldown -= delta;
    switch (ai->ai_mode) {
    case 0:
        if (OV027_ENUM_BOOL(ai->lock_flags & 2)) {
            StageStateMachine_QueueNext(ai, ai->state_death);
            ai->lock_flags |= 1;
            break;
        }
        current = ai->current_state;
        if (OV027_ENUM_BOOL(ai->state_spawn == current) && !OV027_ENUM_BOOL(current == ai->default_state))
            break;
        ai->patrol_timer -= delta;
        if (OV027_ENUM_BOOL(ai->patrol_timer <= g_EnemyMakara_ZeroFx)) {
            StageStateMachine_QueueNext(ai, ai->wander_toggle ? ai->state_wander : ai->state_idle);
            rand_val = FieldRand_Mod(0x78000);
            ai->patrol_timer = g_EnemyMakara_ArmadilloPatrolBase + rand_val;
            ai->wander_toggle = (ai->wander_toggle == 0);
        }
        if (OV027_ENUM_BOOL(ai->attack_cooldown <= g_EnemyMakara_ZeroFx) || ActionEntryPool_CountByKey(action_pool, 2) > 0) {
            ai->attack_delay -= delta;
            if (OV027_ENUM_BOOL(ai->attack_delay <= g_EnemyMakara_ZeroFx)) {
                FieldCache_InsertOrUpdate(action_pool, actor->actor_id, 2, 0, 0, 0);
                ai->ai_mode = 2;
                StageStateMachine_QueueNext(ai, ai->state_curl_up);
                ai->attack_step = 0;
            }
        }
        break;
    case 1:
        if (OV027_ENUM_BOOL(ai->current_state == ai->default_state)) {
            ai->ai_mode = 0;
            StageStateMachine_QueueNext(ai, ai->state_idle);
            rand_val = FieldRand_Mod(0x78000);
            ai->patrol_timer = g_EnemyMakara_ArmadilloPatrolBase + rand_val;
            ai->wander_toggle = 1;
        }
        break;
    case 2:
        switch (ai->attack_step) {
        case 0:
            if (OV027_ENUM_BOOL(ai->current_state == ai->default_state)) {
                if (OV027_ENUM_BOOL(ai->lock_flags & 2)) {
                    StageStateMachine_QueueNext(ai, ai->state_uncurl);
                    ai->attack_step = 2;
                } else {
                    rand_val = FieldRand_Mod(2);
                    StageStateMachine_QueueNext(ai, rand_val == 0 ? ai->state_roll_charge : ai->state_bounce_roll);
                    ai->attack_step = 1;
                }
            }
            break;
        case 1:
            if (OV027_ENUM_BOOL(ai->current_state == ai->default_state)) {
                ActionEntryPool_RemoveByKey(action_pool, actor->actor_id, 2);
                if (OV027_ENUM_BOOL(ai->lock_flags & 2))
                    ai->ai_mode = 0;
                else {
                    StageStateMachine_QueueNext(ai, ai->state_uncurl);
                    ai->attack_step = 2;
                    SaveUtil_RandInRange(&cooldown, &g_EnemyMakara_ArmadilloCooldownMin, &g_EnemyMakara_ArmadilloCooldownMax);
                    ai->attack_cooldown = cooldown;
                }
            }
            break;
        case 2:
            if (OV027_ENUM_BOOL(ai->current_state == ai->default_state)) {
                ActionEntryPool_RemoveByKey(action_pool, actor->actor_id, 2);
                ai->ai_mode = 0;
                StageStateMachine_QueueNext(ai, ai->state_idle);
                rand_val = FieldRand_Mod(0x78000);
                ai->patrol_timer = g_EnemyMakara_ArmadilloPatrolBase + rand_val;
                ai->wander_toggle = 1;
                ai->attack_delay = FieldRand_Mod(0x2d000);
            }
            break;
        }
        break;
    }
}
