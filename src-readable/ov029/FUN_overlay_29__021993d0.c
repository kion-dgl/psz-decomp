// FUN_overlay_29__021993d0 - readable. matched: src/ov029/FUN_overlay_29__021993d0.c
/* Dispatch Korse animation event callbacks for joint burst FX or ranged shot. */
#define OV_SELF_021993D0
#include "psz_ov029.h"

void EnemyArca_KorseHandleAnimEvent(void *actor, int event_kind)
{
    switch (event_kind) {
    case 0:
        EnemyArca_KorseSpawnJointFx(actor);
        break;
    case 1:
        EnemyArca_KorseFireShot(actor);
        break;
    }
}
