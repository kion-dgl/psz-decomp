// FUN_overlay_19__021999a4 - readable. matched: src/ov019/FUN_overlay_19__021999a4.c
/* Release the visual effect handle owned by a Dark Falz charge-orb sub-object. */
#define OV_SELF_021999A4
#include "psz_ov019.h"

void BossDarkFalz_ChargeOrbCleanup(unsigned int *charge_orb, void *actor)
{
    if (charge_orb[12] != ~0U) {
        FieldHandleTable_ReleaseEntry(actor, charge_orb[12]);
        charge_orb[12] = ~0U;
    }
}
