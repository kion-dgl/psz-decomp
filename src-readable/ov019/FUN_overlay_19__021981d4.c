// FUN_overlay_19__021981d4 - readable. matched: src/ov019/FUN_overlay_19__021981d4.c
/* For combat event 3, toggle bit 3 of the hit record according to Dark Falz guard mode. */
#define OV_SELF_021981D4
#include "psz_ov019.h"

void BossDarkFalz_OnGuardEvent(char *actor, unsigned int *hit_record, unsigned int event_id)
{
    if (event_id == 3) {
        if (OV_U32_AT(actor, 0x194) == 1)
            hit_record[10] |= 8;
        else
            hit_record[10] &= ~8U;
    }
}
