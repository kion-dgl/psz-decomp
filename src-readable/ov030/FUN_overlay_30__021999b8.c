// FUN_overlay_30__021999b8 - readable. matched: src/ov030/FUN_overlay_30__021999b8.c
/* Accumulate close-range and far-range damage taken by Phobos to trigger reactive dashes. */
#define OV_SELF_021999B8
#define OV030_ARM_MATH_PRAGMA
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyShrine_PhobosAiOnDamage(EnemyShrinePhobosAi *ai, const short *dmg_amount, const signed char *hit_event)
{
    EnemyShrineVec3 target_pos, delta_vec;
    int dmg_abs, dist_sq;
    EnemyShrineVec3 *actor_pos;
    const EnemyShrineVec3 *delta_ref;

    if (OV030_CPP_BOOL_ZERO(hit_event[10] == 1))
        return;
    dmg_abs = G9Math_Abs(*dmg_amount);
    actor_pos = &ai->actor->pos;
    if (!G10_ActorGetWorldPos(ai->target_id, &target_pos))
        return;
    G10_Vec3Sub(&delta_vec, &target_pos, actor_pos);
    delta_ref = OV030_ADDR_PASSTHRU(const EnemyShrineVec3 *, &delta_vec);
    dist_sq = OV030_FX_SQ_I(delta_ref->z)
            + (OV030_FX_SQ_I(delta_ref->x) + OV030_FX_SQ_I(delta_ref->y));
    if (OV030_CPP_BOOL_NZ(dist_sq >= g_EnemyShrine_PhobosAiParams[2]))
        ai->far_dmg_accum += dmg_abs;
    if (OV030_CPP_BOOL_NZ(dist_sq <= g_EnemyShrine_PhobosAiParams[4]))
        ai->close_dmg_accum += dmg_abs;
}

#ifdef __cplusplus
}
#endif
