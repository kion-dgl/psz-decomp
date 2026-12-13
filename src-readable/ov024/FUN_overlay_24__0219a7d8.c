// FUN_overlay_24__0219a7d8 - readable. matched: src/ov024/FUN_overlay_24__0219a7d8.c
/* Return 1 if the target delta lies in front of the Lizard and within melee bite range. */
#define OV_SELF_0219A7D8
#define OV024_ARM_DOT
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyGurhacia_LizardAi_CanBiteTarget(EnemyGurhaciaLizardAi *ai_ctrl, void *delta_vec)
{
    EnemyGurhaciaVec3 forward;
    int dist;
    G8EnemyActor_GetForward(ai_ctrl->actor, &forward);
    if (Arm_VecDotV5(&forward, delta_vec) < 0)
        return 0;
    G10_Vec3Length(&dist, delta_vec);
    int in_range = OV_BOOL_TEST(dist <= g_EnemyGurhacia_LizardParams[0]);
    if (in_range)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
