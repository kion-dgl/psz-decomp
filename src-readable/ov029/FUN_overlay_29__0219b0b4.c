// FUN_overlay_29__0219b0b4 - readable. matched: src/ov029/FUN_overlay_29__0219b0b4.c
/* Trigger Arkzein flinch once per 20-percent HP threshold unless mid-charge. */
#define OV_SELF_0219B0B4
#include "psz_ov029.h"

void EnemyArca_ArkzeinAiOnHit(EnemyArcaArkzeinAi *ai)
{
    EnemyArcaArkzeinActor *actor = OV_PTR(EnemyArcaArkzeinActor *, ai->actor);
    int cur_hp = actor->current_hp;
    int threshold = actor->hp_threshold_unit * 5;
    if (cur_hp > threshold) {
        if (!(ai->hp_flinch_mask & 1u)) {
            ai->hp_flinch_mask |= 1u;
            if (OV029_IS_ZERO_TEST(ai->state_charge == ai->current_state))
                StageStateMachine_QueueNext(ai, ai->state_flinch);
        }
    } else if (cur_hp * 2 > threshold) {
        if (!(ai->hp_flinch_mask & 2u)) {
            ai->hp_flinch_mask |= 2u;
            if (OV029_IS_ZERO_TEST(ai->state_charge == ai->current_state))
                StageStateMachine_QueueNext(ai, ai->state_flinch);
        }
    } else if (cur_hp * 3 > threshold) {
        if (!(ai->hp_flinch_mask & 4u)) {
            ai->hp_flinch_mask |= 4u;
            if (OV029_IS_ZERO_TEST(ai->state_charge == ai->current_state))
                StageStateMachine_QueueNext(ai, ai->state_flinch);
        }
    } else if (cur_hp * 4 > threshold) {
        if (!(ai->hp_flinch_mask & 8u)) {
            ai->hp_flinch_mask |= 8u;
            if (OV029_IS_ZERO_TEST(ai->state_charge == ai->current_state))
                StageStateMachine_QueueNext(ai, ai->state_flinch);
        }
    }
}
