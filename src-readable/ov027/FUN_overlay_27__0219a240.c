// FUN_overlay_27__0219a240 - readable. matched: src/ov027/FUN_overlay_27__0219a240.c
/* Exit the Mole emerge state: activate collider, clear burrowed flag, and queue idle. */
#define OV_SELF_0219A240
#include "psz_ov027.h"

void EnemyMakara_MoleEmergeExit(EnemyMakaraStateBase *state)
{
    EnemyMakaraMoleAi *ai;
    ColliderList_SetSlotActive(state->actor, 0, 1);
    ai = OV_PTR(EnemyMakaraMoleAi *, state->ai_ctrl);
    ai->next_action = 1;
    ai->ai_flags &= ~4u;
}
