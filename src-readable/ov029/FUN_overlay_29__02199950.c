// FUN_overlay_29__02199950 - readable. matched: src/ov029/FUN_overlay_29__02199950.c
/* Choose next Korse leader or solo state based on distance to target and cooldown windows. */
#define OV_SELF_02199950
#include "psz_ov029.h"

void EnemyArca_KorseAiDecideLeader(EnemyArcaKorseAi *ai)
{
    int at_default = !(ai->current_state != ai->default_state);
    if (OV029_BOOL_NEZ(at_default)) {
        int target_id = EnemyArca_KorseAiGetTargetId(ai);
        EnemyArcaVec3 diff;
        if (StageActor_GetDeltaToTarget(ai->actor, target_id, &diff) == 1) {
            long long dy = diff.y;
            long long dx = diff.x;
            long long dz = diff.z;
            int dz2 = OV029_FX_SQ_I(dz);
            int dx2 = OV029_FX_SQ_I(dx);
            int dy2 = OV029_FX_SQ_I(dy);
            int dist_sq = dz2 + (dx2 + dy2);
            if (EnemyArca_KorseAiAdvanceStrafeCount(ai) == 1) {
                StageStateMachine_QueueNext(ai, ai->state_strafe);
                EnemyArca_KorseAiBroadcastOrder(ai, 2);
            } else if (EnemyArca_KorseAiCheckAimWindow(ai, &dist_sq) == 1) {
                StageStateMachine_QueueNext(ai, ai->state_aim);
                EnemyArca_KorseAiBroadcastOrder(ai, 1);
            } else if (EnemyArca_KorseAiCheckShootWindow(ai, &dist_sq) == 1) {
                StageStateMachine_QueueNext(ai, ai->state_shoot);
                EnemyArca_KorseAiBroadcastOrder(ai, 3);
            } else {
                StageStateMachine_QueueNext(ai, ai->state_strafe);
                EnemyArca_KorseAiBroadcastOrder(ai, 2);
                ai->strafe_repeat_count = 0;
                ai->strafe_repeat_limit = StageActor_RandRange(ai->actor, 3u);
            }
        } else {
            void *aim_state;
            EnemyArca_KorseAiAcquireTarget(ai);
            aim_state = ai->state_aim;
            at_default = !(aim_state != ai->current_state);
            if (at_default == 0) {
                StageStateMachine_QueueNext(ai, aim_state);
                EnemyArca_KorseAiBroadcastOrder(ai, 1);
            }
        }
    }
}
