// FUN_overlay_28__0219a680 - readable. matched: src/ov028/FUN_overlay_28__0219a680.c
/* Return whether Bolix should charge toward its target based on armor and target facing. */
#define OV_SELF_0219A680
#define OV028_ARM_MATH_PRAGMA
#include "psz_ov028.h"

int EnemyParu_BolixAiShouldCharge(EnemyParuBolixAi *ai, EnemyParuVec3 *to_tgt)
{
    EnemyParuVec3 tgt_fwd;
    EnemyParuBolixActor *actor = OV_PTR(EnemyParuBolixActor *, ai->actor);
    if (!actor->armored_mode)
        return 1;
    if (PartyActor_GetForwardVector(actor, ai->target_handle, &tgt_fwd) == 0)
        return 0;
    if (Arm_VecDotV5(&tgt_fwd, to_tgt) < 0)
        return 0;
    return 1;
}
