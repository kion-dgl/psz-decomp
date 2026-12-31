// FUN_overlay_19__02198294 - readable. matched: src/ov019/FUN_overlay_19__02198294.c
/* Return whether Dark Falz animation flag bit 6 is set. */
#define OV_SELF_02198294
#include "psz_ov019.h"

int BossDarkFalz_IsFlagBit6Set(char *actor)
{
    return (OV_U32_AT(actor, 0xd4) & 64) != 0;
}
