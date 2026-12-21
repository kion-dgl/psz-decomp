// FUN_overlay_27__02198598 - readable. matched: src/ov027/FUN_overlay_27__02198598.c
/* Handle Armadillo hit events: reduce attack cooldown and trigger flinch if not rolling. */
#define OV_SELF_02198598
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_ArmadilloAiOnHit(EnemyMakaraArmadilloAi *ai, int unused_hit, int unused_dmg, int attacker_id)
{
    int frame_dt = G8EnemyActor_GetSpeed(ai->actor);
    int step;
    Fx32_MulToDst(&step, &g_EnemyMakara_ArmadilloFlinchDecay, &frame_dt);
    ai->attack_cooldown -= step;
    int cooldown_ready = OV_BOOL_TEST(ai->attack_cooldown <= g_EnemyMakara_ZeroFx);
    if (!cooldown_ready && ai->ai_mode != 2 && attacker_id != ENEMY_MAKARA_HANDLE_NONE) {
        StageStateMachine_QueueNext(ai, ai->state_flinch);
        ai->ai_mode = 1;
    }
}

#ifdef __cplusplus
}
#endif
