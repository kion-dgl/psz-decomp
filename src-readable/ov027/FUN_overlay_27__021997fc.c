// FUN_overlay_27__021997fc - readable. matched: src/ov027/FUN_overlay_27__021997fc.c
/* Disable both Armadillo body and shell hit parts. */
#define OV_SELF_021997FC
#include "psz_ov027.h"

void EnemyMakara_ArmadilloDisableHitParts(void *actor)
{
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    G9EnemyPart_SetHitFlag(actor, 1, 0);
}
