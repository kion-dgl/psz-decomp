// FUN_overlay_19__02198a50 - readable. matched: src/ov019/FUN_overlay_19__02198a50.c
/* Reset Dark Falz's orbit oscillation phase angle to 0x8000. */
#define OV_SELF_02198A50
#include "psz_ov019.h"

void *BossDarkFalz_ResetOrbitPhaseAngle(char *actor)
{
    OV_U16_AT(actor, 0x18c) = DF_YAW_HALF_TURN;
    return actor;
}
