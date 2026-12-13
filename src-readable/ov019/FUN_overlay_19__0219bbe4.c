// FUN_overlay_19__0219bbe4 - readable. matched: src/ov019/FUN_overlay_19__0219bbe4.c
/* Spawn a mouth charge-orb sub-object for the crystal-laser windup. */
#define OV_SELF_0219BBE4
#include "psz_ov019.h"

void BossDarkFalz_CrystalLaserSpawnCharge(int *state)
{
    void *actor = OV_VPTR(state[1]);
    void *charge_orb;

    if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
        charge_orb = psz_new(60);
        if (charge_orb)
            charge_orb = BossDarkFalz_ChargeOrbCtor(charge_orb, 0x24000, 0);
        BossDarkFalz_AddSubObj(actor, charge_orb);
    }
}
