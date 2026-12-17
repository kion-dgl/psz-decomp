// FUN_overlay_19__021997b8 - readable. matched: src/ov019/FUN_overlay_19__021997b8.c
/* Construct a Dark Falz mouth charge-orb sub-object with its charge duration and variant flag. */
#define OV_SELF_021997B8
#include "psz_ov019.h"

void *BossDarkFalz_ChargeOrbCtor(unsigned int *charge_orb, unsigned int duration_fx, unsigned int variant)
{
    BossDarkFalz_SubObjBaseCtor(charge_orb);
    charge_orb[0] = OV_U32(g_BossDarkFalz_ChargeOrbVtable);
    charge_orb[12] = ~0u;
    charge_orb[13] = 0;
    charge_orb[14] = 0;
    charge_orb[13] = duration_fx;
    charge_orb[14] = variant;
    return charge_orb;
}
