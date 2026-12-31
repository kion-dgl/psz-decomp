// FUN_overlay_29__021998c0 - readable. matched: src/ov029/FUN_overlay_29__021998c0.c
/* Dispatch Korse AI decision logic for squad followers or leader/solo units. */
#define OV_SELF_021998C0
#include "psz_ov029.h"

void EnemyArca_KorseAiDecideState(EnemyArcaKorseAi *ai)
{
    ai->has_leader |= g_EnemyArca_KorseSquadState[2] != ENEMY_ARCA_HANDLE_NONE;
    if (EnemyArca_KorseAiIsFollower(ai) == 1)
        EnemyArca_KorseAiSyncFollowerOrder(ai);
    else
        EnemyArca_KorseAiDecideLeader(ai);
}
