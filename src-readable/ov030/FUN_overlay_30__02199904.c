// FUN_overlay_30__02199904 - readable. matched: src/ov030/FUN_overlay_30__02199904.c
/* Tick Phobos AI: sync target, evaluate attack/dash triggers, and decrement cooldown timers. */
#define OV_SELF_02199904
#include "psz_ov030.h"

void EnemyShrine_PhobosAiUpdate(EnemyShrinePhobosAi *ai)
{
    int frame_dt;
    EnemyShrine_PhobosAiSyncTarget(ai);
    ai->in_melee_cone = 0;
    if (OV030_ENUM_BOOL(ai->approach_state == ai->cur_state)) {
        if (!EnemyShrine_PhobosAiTryAttack(ai))
            EnemyShrine_PhobosAiTryDamageDash(ai);
    } else if (OV030_ENUM_BOOL(ai->cur_state == ai->default_state))
        StageStateMachine_QueueNext(ai, ai->approach_state);
    frame_dt = G8EnemyActor_GetSpeed(ai->actor);
    if (ai->in_melee_cone)
        ai->melee_hold_timer -= frame_dt;
    else
        ai->melee_hold_timer = g_EnemyShrine_PhobosAiParams[0];
    if (OV030_ENUM_BOOL(ai->slash_cooldown > g_EnemyShrine_ZeroFx))
        ai->slash_cooldown -= frame_dt;
    if (OV030_ENUM_BOOL(ai->bash_cooldown > g_EnemyShrine_ZeroFx))
        ai->bash_cooldown -= frame_dt;
    if (OV030_ENUM_BOOL(ai->throw_cooldown > g_EnemyShrine_ZeroFx))
        ai->throw_cooldown -= frame_dt;
}
