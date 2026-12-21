// FUN_overlay_28__02198b68 - readable. matched: src/ov028/FUN_overlay_28__02198b68.c
/* Handle a damage hit event on Pobomma by queuing the flinch state. */
#define OV_SELF_02198B68
#include "psz_ov028.h"

void EnemyParu_PobommaAiOnHit(EnemyParuPobommaAi *ai, unsigned int hit_info, unsigned int attacker, unsigned int hit_event)
{
    if (hit_event != ENEMY_PARU_HANDLE_NONE_U) {
        StageStateMachine_QueueNext(ai, ai->state_flinch);
        ai->next_action = 0;
    }
}
