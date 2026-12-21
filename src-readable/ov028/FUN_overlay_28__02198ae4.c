// FUN_overlay_28__02198ae4 - readable. matched: src/ov028/FUN_overlay_28__02198ae4.c
/* Select and queue the next Pobomma AI state when the machine returns to default. */
#define OV_SELF_02198AE4
#include "psz_ov028.h"

void EnemyParu_PobommaAiThink(EnemyParuPobommaAi *ai)
{
    if (OV028_IS_TRUE(ai->cur_state == ai->default_state)) {
        EnemyParuPobommaActor *actor = OV_PTR(EnemyParuPobommaActor *, ai->actor);
        ai->target_handle = EnemyAI_FindNearestTarget(actor, &actor->pos);
        switch (ai->next_action) {
        case 0:
            StageStateMachine_QueueNext(ai, ai->state_idle);
            break;
        case 1:
            ai->hop_counter = 0;
            StageStateMachine_QueueNext(ai, ai->state_bomb_throw);
            break;
        case 2:
            ai->hop_counter = 0;
            StageStateMachine_QueueNext(ai, ai->state_melee);
            break;
        case 3:
            ai->hop_counter += 2;
            StageStateMachine_QueueNext(ai, ai->state_hop_forward);
            break;
        case 4:
            ai->hop_counter++;
            StageStateMachine_QueueNext(ai, ai->state_turn_hop);
            break;
        }
    }
}
