// FUN_overlay_27__02198874 - readable. matched: src/ov027/FUN_overlay_27__02198874.c
/* Enter the Armadillo bounce-roll attack: start roll spin and initialize bounce counters. */
#define OV_SELF_02198874
#include "psz_ov027.h"

void EnemyMakara_ArmadilloBounceRollEnter(EnemyMakaraArmadilloBounceState *state)
{
    EnemyMakaraArmadilloActor *actor = OV_PTR(EnemyMakaraArmadilloActor *, state->actor);
    EnemyMakara_ArmadilloStartRoll(actor);
    EnemyMakara_ArmadilloSyncHitParts(actor);
    state->elapsed = g_EnemyMakara_ZeroFx;
    state->spin_fx_handle = g_EnemyMakara_InvalidPropHandle;
    state->slam_collider = g_EnemyMakara_InvalidColliderHandle;
    state->hop_timer = g_EnemyMakara_ZeroFx;
    state->hop_speed = g_EnemyMakara_ArmadilloBounceParams[6];
    state->move_yaw = actor->yaw;
    state->max_bounces = FieldRand_Mod(4) + 6;
    state->bounce_count = 0;
    state->finishing = 0;
    state->phase = 0;
}
