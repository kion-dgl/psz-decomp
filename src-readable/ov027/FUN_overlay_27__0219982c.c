// FUN_overlay_27__0219982c - readable. matched: src/ov027/FUN_overlay_27__0219982c.c
/* Enable guard flags on both Armadillo body and shell parts during rolling attacks. */
#define OV_SELF_0219982C
#include "psz_ov027.h"

void EnemyMakara_ArmadilloEnableGuard(void *actor)
{
    G9EnemyPart_SetGuardFlag(actor, 0, 1);
    G9EnemyPart_SetGuardFlag(actor, 1, 1);
}
