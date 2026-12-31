// FUN_overlay_27__0219a1f0 - readable. matched: src/ov027/FUN_overlay_27__0219a1f0.c
/* Query the world position of the Mole AI current target handle. */
#define OV_SELF_0219A1F0
#include "psz_ov027.h"

int EnemyMakara_MoleAiGetTargetPos(EnemyMakaraMoleAi *ai, void *out_pos)
{
    return OV027_CALL_GET_ACTOR_POS(ai->target_handle, out_pos);
}
