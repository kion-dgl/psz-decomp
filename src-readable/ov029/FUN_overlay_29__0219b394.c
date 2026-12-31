// FUN_overlay_29__0219b394 - readable. matched: src/ov029/FUN_overlay_29__0219b394.c
/* Test whether Arkzein (non-rare) can fire a homing orb toward a frontal target. */
#define OV_SELF_0219B394
#define OV029_ARM_DOT_PRAGMA
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyArca_ArkzeinAiCanOrbShot(EnemyArcaArkzeinAi *ai, const EnemyArcaVec3 *delta)
{
    EnemyArcaArkzeinActor *actor = OV_PTR(EnemyArcaArkzeinActor *, ai->actor);
    EnemyArcaVec3 norm_dir;
    EnemyArcaVec3 forward;
    if (**actor->species_info == ENEMY_ARCA_SPECIES_ARKZEIN_R)
        return 0;
    int orb_active = OV_BOOL_TEST(actor->homing_orb.timer != 0);
    if (orb_active == 1)
        return 0;
    Vec3Fx_CopyNormalize(&norm_dir, delta);
    G8EnemyActor_GetForward(actor, &forward);
    return Arm_VecDotV5(&forward, &norm_dir) >= g_EnemyArca_ArkzeinAiParams[2];
}

#ifdef __cplusplus
}
#endif
