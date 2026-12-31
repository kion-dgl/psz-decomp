// FUN_overlay_29__0219b188 - readable. matched: src/ov029/FUN_overlay_29__0219b188.c
/* Select the next Arkzein AI attack or movement state based on target range and angle. */
#define OV_SELF_0219B188
#include "psz_ov029.h"

void EnemyArca_ArkzeinAiDecideState(EnemyArcaArkzeinAi *ai)
{
    struct {
        int dist_sq;
        EnemyArcaVec3 delta;
    } frame;

    if (EnemyArca_ArkzeinAiIsBusy(ai) == 1)
        return;
    if (StageActor_GetDeltaToTarget(ai->actor, ai->target_id, &frame.delta) == 1) {
        G10_Vec3Length(&frame.dist_sq, &frame.delta);
        if (EnemyArca_ArkzeinAiCanCharge(ai, &frame.dist_sq) == 1) {
            StageStateMachine_QueueNext(ai, ai->state_charge);
            return;
        }
        if (EnemyArca_ArkzeinAiIsCloseRange(ai, &frame.dist_sq) == 1) {
            if (EnemyArca_ArkzeinAiCanMissile(ai, &frame.delta) == 1) {
                StageStateMachine_QueueNext(ai, ai->state_missile);
                ai->attack_cooldown_flag = 1;
                return;
            }
            if (EnemyArca_ArkzeinAiCanRearAttack(ai, &frame.delta) == 1) {
                StageStateMachine_QueueNext(ai, ai->state_rear_attack);
                ai->attack_cooldown_flag = 1;
                return;
            }
            if (ai->attack_cooldown_flag == 0)
                StageStateMachine_QueueNext(ai, ai->state_approach);
            else {
                StageStateMachine_QueueNext(ai, ai->state_idle);
                ai->attack_cooldown_flag = 0;
            }
        } else {
            if (EnemyArca_ArkzeinAiCanOrbShot(ai, &frame.delta) == 1) {
                StageStateMachine_QueueNext(ai, ai->state_orb_shot);
                return;
            }
            StageStateMachine_QueueNext(ai, ai->state_approach);
            ai->attack_cooldown_flag = 0;
        }
    } else {
        EnemyArca_ArkzeinAiAcquireTarget(ai);
        StageStateMachine_QueueNext(ai, ai->state_idle);
    }
}
