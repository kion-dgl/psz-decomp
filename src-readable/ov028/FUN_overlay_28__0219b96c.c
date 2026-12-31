// FUN_overlay_28__0219b96c - readable. matched: src/ov028/FUN_overlay_28__0219b96c.c
/* Enter Izmaela ranged-shot state, dropping inactive targets or starting track 6. */
#define OV_SELF_0219B96C
#include "psz_ov028.h"

void EnemyParu_IzmaelaShotEnter(EnemyParuStateBase *state)
{
    EnemyParuIzmaelaAi *ai = OV_PTR(EnemyParuIzmaelaAi *, state->ai_ctrl);
    void *target_player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyParu_FieldActorMgr, ai->target_handle));
    if (target_player && !G8Actor_IsReadyForWarp(target_player)) {
        ai->target_handle = ENEMY_PARU_HANDLE_NONE;
        StageStateMachine_QueueDefault(state->ai_ctrl);
    } else
        StageEvent_StartTrack(state->actor, 0, 6, ENEMY_PARU_FX_ONE, 0);
}
