// FUN_overlay_29__02199874 - readable. matched: src/ov029/FUN_overlay_29__02199874.c
/* Transition Korse AI to flinch state unless panicking and broadcast flinch order. */
#define OV_SELF_02199874
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyArca_KorseAiOnHit(EnemyArcaKorseAi *ai, int hit_kind, int hit_power, int hit_reaction)
{
    int in_panic = OV_BOOL_TEST(ai->state_panic == ai->current_state);
    if (in_panic == 1)
        return;
    if (hit_reaction == ENEMY_ARCA_HANDLE_NONE)
        return;
    StageStateMachine_QueueNext(ai, ai->state_flinch);
    EnemyArca_KorseAiBroadcastOrder(ai, 4);
}

#ifdef __cplusplus
}
#endif
