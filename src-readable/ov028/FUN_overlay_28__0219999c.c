// FUN_overlay_28__0219999c - readable. matched: src/ov028/FUN_overlay_28__0219999c.c
/* Handle a damage hit on Frunaked by queuing flinch and locking onto the attacker. */
#define OV_SELF_0219999C
#include "psz_ov028.h"

void EnemyParu_FrunakedAiOnHit(EnemyParuFrunakedAi *ai, unsigned int hit_info, const int *attacker_ptr, int hit_event)
{
    if (hit_event != ENEMY_PARU_HANDLE_NONE) {
        StageStateMachine_QueueNext(ai, ai->state_flinch);
        ai->cycle_phase = 2;
        if (*attacker_ptr != ENEMY_PARU_HANDLE_NONE) {
            ai->target_handle = *attacker_ptr;
            ai->keep_target = 1;
        }
    }
}
