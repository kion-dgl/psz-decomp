// FUN_overlay_27__02198000 - readable. matched: src/ov027/FUN_overlay_27__02198000.c
/* Construct the Armadillo AI controller, randomize timers, and allocate all nine states. */
#define OV_SELF_02198000
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloAiCtor(EnemyMakaraArmadilloAi *ai)
{
    void *state;
    int cooldown;
    StageStateHost_CtorA(ai);
    ai->vtable = g_EnemyMakara_ArmadilloAiVtable;
    ai->target_timer = OV_S32(g_EnemyMakara_ZeroFxSym);
    ai->target_handle = ENEMY_MAKARA_HANDLE_NONE;
    ai->prev_sub_kind = ENEMY_MAKARA_HANDLE_NONE;
    ai->pad_3c = 0;
    ai->target_sync_pending = 0;
    ai->state_spawn = 0;
    ai->state_death = 0;
    ai->state_idle = 0;
    ai->state_wander = 0;
    ai->state_curl_up = 0;
    ai->state_uncurl = 0;
    ai->state_roll_charge = 0;
    ai->state_bounce_roll = 0;
    ai->state_flinch = 0;
    ai->ai_mode = 0;
    ai->wander_toggle = 1;
    ai->patrol_timer = OV_S32(g_EnemyMakara_ZeroFxSym);
    ai->attack_delay = FieldRand_Mod(184320);
    SaveUtil_RandInRange(&cooldown, &g_EnemyMakara_ArmadilloCooldownMin, &g_EnemyMakara_ArmadilloCooldownMax);
    ai->attack_cooldown = cooldown;
    ai->attack_step = 0;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_ArmadilloSpawnStateCtor(state);
    ai->state_spawn = state;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_ArmadilloDeathStateCtor(state);
    ai->state_death = state;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_ArmadilloIdleStateCtor(state);
    ai->state_idle = state;
    state = psz_new(24);
    if (state)
        state = EnemyMakara_ArmadilloWanderStateCtor(state);
    ai->state_wander = state;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_ArmadilloCurlUpStateCtor(state);
    ai->state_curl_up = state;
    state = psz_new(20);
    if (state)
        state = EnemyMakara_ArmadilloUncurlStateCtor(state);
    ai->state_uncurl = state;
    state = psz_new(40);
    if (state)
        state = EnemyMakara_ArmadilloRollChargeStateCtor(state);
    ai->state_roll_charge = state;
    state = psz_new(56);
    if (state)
        state = EnemyMakara_ArmadilloBounceRollStateCtor(state);
    ai->state_bounce_roll = state;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_ArmadilloFlinchStateCtor(state);
    ai->state_flinch = state;
    return ai;
}
