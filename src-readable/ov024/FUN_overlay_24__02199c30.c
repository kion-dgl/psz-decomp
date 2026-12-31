// FUN_overlay_24__02199c30 - readable. matched: src/ov024/FUN_overlay_24__02199c30.c
/* Finish Lion breath attack, roll a rest cooldown, and optionally chain into roar. */
#define OV_SELF_02199C30
#include "psz_ov024.h"

void EnemyGurhacia_LionBreathState_Update(EnemyGurhaciaStateBase *state)
{
    void *actor = state->actor;
    EnemyGurhaciaLionAi *ai_ctrl = OV_PTR(EnemyGurhaciaLionAi *, state->ai_ctrl);
    int cooldown_fx;
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        StageEvent_StartTrack(actor, 0, 1, ENEMY_GURHACIA_FX_ONE, 0);
        StageStateMachine_QueueDefault(ai_ctrl);
        SaveUtil_RandInRange(&cooldown_fx, g_EnemyGurhacia_LionBreathCooldownMin,
                             g_EnemyGurhacia_LionBreathCooldownMax);
        EnemyGurhacia_LionAi_SetCooldown(ai_ctrl, cooldown_fx);
        if (FieldRng_RollPercentChance(30))
            ai_ctrl->forced_action = 2;
    }
}
