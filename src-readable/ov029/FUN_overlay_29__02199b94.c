// FUN_overlay_29__02199b94 - readable. matched: src/ov029/FUN_overlay_29__02199b94.c
/* Return the shared squad target ID when following Akorse, or the local target ID. */
#define OV_SELF_02199B94
#include "psz_ov029.h"

int EnemyArca_KorseAiGetTargetId(EnemyArcaKorseAi *ai)
{
    if (ai->has_leader == 1)
        return g_EnemyArca_KorseSquadState[1];
    return ai->local_target_id;
}
