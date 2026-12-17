// FUN_overlay_29__02198888 - readable. matched: src/ov029/FUN_overlay_29__02198888.c
/* Dispatch Finjer animation event callbacks for boost FX, species FX, or ranged shot. */
#define OV_SELF_02198888
#include "psz_ov029.h"

void EnemyArca_FinjerHandleAnimEvent(void *actor, int event_kind)
{
    switch (event_kind) {
    case 2:
        EnemyArca_FinjerSpawnSpeciesFx(actor);
        break;
    case 1:
        EnemyArca_FinjerSpawnJointFx(actor);
        break;
    case 3:
        EnemyArca_FinjerFireShot(actor);
        break;
    }
}
