// FUN_overlay_26__0219a4a8 - readable. matched: src/ov026/FUN_overlay_26__0219a4a8.c
/* Dispatch Stagg animation callback event 2 to fire the ice projectile. */
#define OV_SELF_0219A4A8
#include "psz_ov026.h"

void EnemyRioh_StaggHandleAnimEvent(void *actor, int event_code)
{
    if (event_code == 2)
        EnemyRioh_StaggFireIceShot(actor);
}
