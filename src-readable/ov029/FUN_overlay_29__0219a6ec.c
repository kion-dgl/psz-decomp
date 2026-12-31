// FUN_overlay_29__0219a6ec - readable. matched: src/ov029/FUN_overlay_29__0219a6ec.c
/* Dispatch Arkzein animation event callbacks for burst FX, missile salvo, or homing orb. */
#define OV_SELF_0219A6EC
#include "psz_ov029.h"

void EnemyArca_ArkzeinHandleAnimEvent(void *actor, unsigned int event_kind)
{
    switch (event_kind) {
    case 0:
        EnemyArca_ArkzeinSpawnBurstFx(actor);
        break;
    case 2:
        EnemyArca_ArkzeinLaunchMissile(actor, 0);
        break;
    case 1:
        EnemyArca_ArkzeinLaunchMissile(actor, 1);
        break;
    case 3:
        EnemyArca_ArkzeinLaunchMissile(actor, 2);
        break;
    case 4:
        EnemyArca_ArkzeinLaunchOrb(actor, 0);
        break;
    }
}
