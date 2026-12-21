// FUN_overlay_19__0219abb0 - readable. matched: src/ov019/FUN_overlay_19__0219abb0.c
/* Return 1 if a perimeter crystal is in ready state 1, or 0 otherwise. */
#define OV_SELF_0219ABB0
#include "psz_ov019.h"

unsigned int BossDarkFalz_CrystalIsReady(int crystal_addr)
{
    if (OV_S32_AT(crystal_addr, 36) == 1)
        return 1;
    return 0;
}
