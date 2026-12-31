// FUN_overlay_24__02198fb0 - readable. matched: src/ov024/FUN_overlay_24__02198fb0.c
/* Disable the Lion actor's part-0 guard flag via Thumb tail call. */
#define OV_SELF_02198FB0
#include "psz_ov024.h"

void EnemyGurhacia_LionActor_DisableGuard(void *actor)
{
    OV024_CALL_SET_GUARD_FLAG(actor, 0, 0);
}
