// FUN_overlay_29__02199610 - readable. matched: src/ov029/FUN_overlay_29__02199610.c
/* Construct the Korse AI controller and allocate its seven AI state objects. */
#define OV_SELF_02199610
#include "psz_ov029.h"

void *EnemyArca_KorseAiCtor(EnemyArcaKorseAi *ai)
{
    void *state_obj;
    StageStateHost_CtorA(ai);
    ai->vtable = OV029_PTR_VPTR(g_EnemyArca_KorseAiVt);
    ai->state_spawn = 0;
    ai->state_strafe = 0;
    ai->state_flinch = 0;
    ai->state_death = 0;
    ai->state_panic = 0;
    ai->state_shoot = 0;
    ai->state_aim = 0;
    ai->local_target_id = ENEMY_ARCA_HANDLE_NONE;
    ai->formation_slot = ENEMY_ARCA_HANDLE_NONE;
    ai->aim_cooldown_flag = 0;
    ai->shoot_cooldown_flag = 0;
    ai->strafe_repeat_limit = 0;
    ai->strafe_repeat_count = 0;
    ai->last_synced_order = 0;
    ai->has_leader = 0;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_KorseSpawnStateCtor(state_obj);
    ai->state_spawn = state_obj;
    state_obj = psz_new(20u);
    if (state_obj)
        state_obj = EnemyArca_KorseStrafeStateCtor(state_obj);
    ai->state_strafe = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_KorseFlinchStateCtor(state_obj);
    ai->state_flinch = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyArca_KorseDeathStateCtor(state_obj);
    ai->state_death = state_obj;
    state_obj = psz_new(24u);
    if (state_obj)
        state_obj = EnemyArca_KorsePanicStateCtor(state_obj);
    ai->state_panic = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_KorseShootStateCtor(state_obj);
    ai->state_shoot = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyArca_KorseAimStateCtor(state_obj);
    ai->state_aim = state_obj;
    return ai;
}
