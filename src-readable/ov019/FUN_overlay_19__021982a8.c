// FUN_overlay_19__021982a8 - readable. matched: src/ov019/FUN_overlay_19__021982a8.c
/* Return whether Dark Falz animation flag bit 11 is set. */
#define OV_SELF_021982A8
#include "psz_ov019.h"

int BossDarkFalz_IsFlagBit11Set(char *actor)
{
    return (OV_U32_AT(actor, 0xd4) & 0x800) != 0;
}
