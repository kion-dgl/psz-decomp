// FUN_overlay_29__0219adc8 - readable. matched: src/ov029/FUN_overlay_29__0219adc8.c
/* Construct the Arkzein AI controller and allocate its nine AI state objects. */
#define OV_SELF_0219ADC8
#include "psz_ov029.h"

void *EnemyArca_ArkzeinAiCtor(EnemyArcaArkzeinAi *ai)
{
    void *state_obj;
    StageStateHost_CtorA(ai);
    ai->vtable = OV029_PTR_VPTR(g_EnemyArca_ArkzeinAiVt);
    ai->state_spawn = 0;
    ai->state_death = 0;
    ai->state_flinch = 0;
    ai->state_idle = 0;
    ai->state_approach = 0;
    ai->state_charge = 0;
    ai->state_missile = 0;
    ai->state_orb_shot = 0;
    ai->state_rear_attack = 0;
    ai->target_id = ENEMY_ARCA_HANDLE_NONE;
    ai->attack_cooldown_flag = 0;
    ai->hp_flinch_mask = 0;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinSpawnStateCtor(state_obj);
    ai->state_spawn = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinFlinchStateCtor(state_obj);
    ai->state_flinch = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinDeathStateCtor(state_obj);
    ai->state_death = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinRearAttackStateCtor(state_obj);
    ai->state_rear_attack = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinOrbShotStateCtor(state_obj);
    ai->state_orb_shot = state_obj;
    state_obj = psz_new(20u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinChargeStateCtor(state_obj);
    ai->state_charge = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinMissileStateCtor(state_obj);
    ai->state_missile = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinIdleStateCtor(state_obj);
    ai->state_idle = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyArca_ArkzeinApproachStateCtor(state_obj);
    ai->state_approach = state_obj;
    return ai;
}
