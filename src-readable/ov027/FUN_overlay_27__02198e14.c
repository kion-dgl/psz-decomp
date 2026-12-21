// FUN_overlay_27__02198e14 - readable. matched: src/ov027/FUN_overlay_27__02198e14.c
/* Enter the Armadillo roll-charge attack: start roll spin and pick charge duration. */
#define OV_SELF_02198E14
#include "psz_ov027.h"

void EnemyMakara_ArmadilloRollChargeEnter(EnemyMakaraArmadilloRollState *state)
{
    unsigned long long rng_next;
    void *actor = state->actor;
    EnemyMakara_ArmadilloStartRoll(actor);
    EnemyMakara_ArmadilloSyncHitParts(actor);
    rng_next = OV027_RNG_STEP(g_EnemyMakara_RngState);
    g_EnemyMakara_RngState[0] = rng_next;
    state->duration = g_EnemyMakara_ArmadilloRollParams[3] + OV027_RNG_SCALE(rng_next, 0x78000ull);
    state->elapsed = g_EnemyMakara_ZeroFx;
    state->spin_fx_handle = g_EnemyMakara_InvalidPropHandle;
    state->roll_collider = g_EnemyMakara_InvalidColliderHandle;
    state->phase = 0;
    state->roll_speed = g_EnemyMakara_ZeroFx;
    state->stopping = 0;
}
