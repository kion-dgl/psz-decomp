// FUN_overlay_28__021999d8 - readable. matched: src/ov028/FUN_overlay_28__021999d8.c
/* Resolve Frunaked's current target world position if a valid target handle is set. */
#define OV_SELF_021999D8
#include "psz_ov028.h"

int EnemyParu_FrunakedAiGetTargetPos(EnemyParuFrunakedAi *ai, void *out_pos)
{
    unsigned int tgt_handle = OV_U32(ai->target_handle);
    if (tgt_handle != ENEMY_PARU_HANDLE_NONE_U)
        return G10_ActorGetWorldPos(tgt_handle, out_pos);
    return 0;
}
