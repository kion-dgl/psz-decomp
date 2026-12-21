// FUN_overlay_19__0219c99c - readable. matched: src/ov019/FUN_overlay_19__0219c99c.c
/* Spawn a mouth charge-orb sub-object for Dark Falz's mega-beam windup. */
#define OV_SELF_0219C99C
#include "psz_ov019.h"

void BossDarkFalz_MegaBeamSpawnCharge(int *state)
{
    void *actor = OV_VPTR(state[1]);
    void *charge_orb;

    if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
        charge_orb = psz_new(60);
        if (charge_orb)
            charge_orb = BossDarkFalz_ChargeOrbCtor(charge_orb, 0x60000, state[4]);
        BossDarkFalz_AddSubObj(actor, charge_orb);
    }
}
