// FUN_overlay_29__0219b2cc - readable. matched: src/ov029/FUN_overlay_29__0219b2cc.c
/* Test whether Arkzein can launch its frontal missile salvo toward the target. */
#define OV_SELF_0219B2CC
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyArca_ArkzeinAiCanMissile(EnemyArcaArkzeinAi *ai, const EnemyArcaVec3 *delta)
{
    int dist_sq;
    EnemyArcaVec3 norm_dir, forward;
    void *actor;

    if (ai->attack_cooldown_flag == 1)
        return 0;
    G10_Vec3Length(&dist_sq, delta);
    if (OV029_CPP_BOOL_NZ(dist_sq > g_EnemyArca_ArkzeinAiParams[4]))
        return 0;
    actor = ai->actor;
    Vec3Fx_CopyNormalize(&norm_dir, delta);
    G8EnemyActor_GetForward(actor, &forward);
    return Arm_VecDotV5(&forward, &norm_dir) >= g_EnemyArca_ArkzeinAiParams[1];
}

#ifdef __cplusplus
}
#endif
