// FUN_overlay_30__02199edc - readable. matched: src/ov030/FUN_overlay_30__02199edc.c
/* Reset all fields of a Phobos boomerang blade state record to inactive defaults. */
#define OV_SELF_02199EDC
#define OV030_ZERO_VEC_U32
#include "psz_ov030.h"

void EnemyShrine_PhobosBladeReset(EnemyShrinePhobosBladeInit *blade)
{
    blade->paused = ENEMY_SHRINE_HANDLE_NONE;
    blade->pos = g_EnemyShrine_ZeroVec;
    blade->speed = OV_U32(g_EnemyShrine_ZeroFx);
    blade->anim_elapsed = OV_U32(g_EnemyShrine_ZeroFx);
    blade->timer = OV_U32(g_EnemyShrine_ZeroFx);
    blade->returning = 0;
    blade->turn_rate = 0;
    blade->yaw = 0;
    blade->spin = 0;
    blade->bank = 0;
    blade->target_id = ENEMY_SHRINE_HANDLE_NONE;
    blade->col_handle_f = g_EnemyShrine_InvalidColliderFloat;
    blade->flags = 0;
    blade->effect_id_f = g_EnemyShrine_InvalidEffectFloat;
}
