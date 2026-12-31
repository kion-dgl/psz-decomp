// FUN_overlay_27__02199814 - readable. matched: src/ov027/FUN_overlay_27__02199814.c
/* Disable guard flags on both Armadillo body and shell parts. */
#define OV_SELF_02199814
#include "psz_ov027.h"

void EnemyMakara_ArmadilloDisableGuard(void *actor)
{
    G9EnemyPart_SetGuardFlag(actor, 0, 0);
    G9EnemyPart_SetGuardFlag(actor, 1, 0);
}
