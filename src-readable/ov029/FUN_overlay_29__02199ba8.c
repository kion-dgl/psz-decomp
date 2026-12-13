// FUN_overlay_29__02199ba8 - readable. matched: src/ov029/FUN_overlay_29__02199ba8.c
/* Clear both local and shared Korse squad target IDs. */
#define OV_SELF_02199BA8
#include "psz_ov029.h"

void *EnemyArca_KorseAiClearTargetId(EnemyArcaKorseAi *ai)
{
    int *squad_state = g_EnemyArca_KorseSquadState;
    ai->local_target_id = ENEMY_ARCA_HANDLE_NONE;
    squad_state[1] = ENEMY_ARCA_HANDLE_NONE;
    return squad_state;
}
