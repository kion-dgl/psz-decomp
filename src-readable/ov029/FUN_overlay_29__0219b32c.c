// FUN_overlay_29__0219b32c - readable. matched: src/ov029/FUN_overlay_29__0219b32c.c
/* Test whether Arkzein should execute its rear attack against a target behind it. */
#define OV_SELF_0219B32C
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyArca_ArkzeinAiCanRearAttack(EnemyArcaArkzeinAi *ai, const EnemyArcaVec3 *delta)
{
    void *actor;
    EnemyArcaVec3 norm_dir, forward;
    int facing_dot, rear_thresh, neg_one;

    if (ai->attack_cooldown_flag == 1)
        return 0;
    actor = ai->actor;
    Vec3Fx_CopyNormalize(&norm_dir, delta);
    G8EnemyActor_GetForward(actor, &forward);
    facing_dot = Arm_VecDotV5(&forward, &norm_dir);
    neg_one = ENEMY_ARCA_FX_NEG_ONE;
    Fx32_MulToDst(&rear_thresh, &g_EnemyArca_ArkzeinOrbCosThresh, &neg_one);
    if (OV029_CPP_BOOL_NZ(facing_dot > rear_thresh))
        return 0;
    return StageActor_RandRange(actor, 2u) == 0;
}

#ifdef __cplusplus
}
#endif
