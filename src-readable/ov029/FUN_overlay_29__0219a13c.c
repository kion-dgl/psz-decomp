// FUN_overlay_29__0219a13c - readable. matched: src/ov029/FUN_overlay_29__0219a13c.c
/* Enter Korse shoot state: abort if target is unavailable, else start shoot track. */
#define OV_SELF_0219A13C
#include "psz_ov029.h"

void EnemyArca_KorseShootEnter(EnemyArcaStateBase *state)
{
    void *ai = state->ai_ctrl;
    void *target_obj = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyArca_FieldActorMgr, EnemyArca_KorseAiGetTargetId(ai)));
    if (target_obj && !G8Actor_IsReadyForWarp(target_obj)) {
        EnemyArca_KorseAiClearTargetId(ai);
        StageStateMachine_QueueDefault(ai);
    } else
        StageEvent_StartTrack(state->actor, 0, 3, ENEMY_ARCA_FX_ONE, 0);
}
