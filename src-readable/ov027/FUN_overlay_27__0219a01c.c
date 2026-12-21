// FUN_overlay_27__0219a01c - readable. matched: src/ov027/FUN_overlay_27__0219a01c.c
/* Update the Mole AI controller: refresh nearest target or queue the next action state. */
#define OV_SELF_0219A01C
#include "psz_ov027.h"

void EnemyMakara_MoleAiUpdate(EnemyMakaraMoleAi *ai)
{
    if (OV027_ENUM_BOOL(ai->state_burrow == ai->current_state) ||
        OV027_ENUM_BOOL(ai->state_idle == ai->current_state)) {
        EnemyMakaraActorBase *actor = OV_PTR(EnemyMakaraActorBase *, ai->actor);
        ai->target_handle = EnemyAI_FindNearestTarget(actor, &actor->pos);
        return;
    }
    if (OV027_ENUM_BOOL(ai->current_state == ai->default_state)) {
        switch (ai->next_action) {
        case 0: StageStateMachine_QueueNext(ai, ai->state_emerge); break;
        case 1: StageStateMachine_QueueNext(ai, ai->state_idle); break;
        case 2: StageStateMachine_QueueNext(ai, ai->state_chase); break;
        case 3: StageStateMachine_QueueNext(ai, ai->state_claw); break;
        case 4: StageStateMachine_QueueNext(ai, ai->state_rock); break;
        case 5: StageStateMachine_QueueNext(ai, ai->state_guard); break;
        }
    }
}
