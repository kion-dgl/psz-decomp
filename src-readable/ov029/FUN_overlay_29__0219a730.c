// FUN_overlay_29__0219a730 - readable. matched: src/ov029/FUN_overlay_29__0219a730.c
/* Tick both Arkzein homing orb and missile salvo projectiles. */
#define OV_SELF_0219A730
#include "psz_ov029.h"

void EnemyArca_ArkzeinUpdateProjectiles(void *actor)
{
    EnemyArca_ArkzeinUpdateOrb(actor);
    EnemyArca_ArkzeinUpdateMissiles(actor);
}
