// FUN_overlay_28__0219b3c0 - readable. matched: src/ov028/FUN_overlay_28__0219b3c0.c
/* Handle a damage hit on Izmaela, disarming orb detonation and clearing target on hit kind 3. */
#define OV_SELF_0219B3C0
#include "psz_ov028.h"

void EnemyParu_IzmaelaAiOnHit(EnemyParuIzmaelaAi *ai, const signed char *hit_record, unsigned int attacker, int hit_event)
{
    if (hit_event != ENEMY_PARU_HANDLE_NONE)
        StageStateMachine_QueueNext(ai, ai->state_flinch);
    ai->orb_armed = 0;
    if (hit_record[12] == 3)
        ai->target_handle = ENEMY_PARU_HANDLE_NONE;
}
