// FUN_overlay_27__0219b90c - readable. matched: src/ov027/FUN_overlay_27__0219b90c.c
/* Handle Tiger hit callback: queue flinch state when hit by a valid attacker. */
#define OV_SELF_0219B90C
#include "psz_ov027.h"

void EnemyMakara_TigerAiOnHit(EnemyMakaraTigerAi *ai, unsigned int unused_hit, unsigned int unused_dmg, unsigned int attacker_id)
{
    if (attacker_id != ENEMY_MAKARA_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai, ai->state_flinch);
}
