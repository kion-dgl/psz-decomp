// FUN_overlay_19__021997e4 - readable. matched: src/ov019/FUN_overlay_19__021997e4.c
/* Deleting destructor for a Dark Falz charge-orb sub-object. */
#define OV_SELF_021997E4
#include "psz_ov019.h"

char *BossDarkFalz_ChargeOrbDeletingDtor(char *charge_orb)
{
    psz_delete(charge_orb);
    return charge_orb;
}
