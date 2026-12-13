// FUN_overlay_24__02198fa4 - readable. matched: src/ov024/FUN_overlay_24__02198fa4.c
/* Enable the Lion actor's part-0 guard flag. */
#define OV_SELF_02198FA4
#include "psz_ov024.h"

void EnemyGurhacia_LionActor_EnableGuard(void *actor)
{
    G9EnemyPart_SetGuardFlag(actor, 0, 1);
}
