// FUN_overlay_20__0219d400 - readable. matched: src/ov020/FUN_overlay_20__0219d400.c
/* Allocate the 6-slot flame pillar hazard pool and reset every slot. */
#define OV_SELF_0219D400
#include "psz_ov020.h"

void BossReyburn_FlamePillarPoolAlloc(unsigned char *actor_bytes)
{
    int slot_idx;
    OV_VPTR_AT(actor_bytes, 220) = G10_HeapAllocArray(
        6, 28, 0, OV020_INIT_CB(g_BossReyburn_FlamePillarCtorThunk), 0);
    for (slot_idx = 0; slot_idx < 6; slot_idx++)
        BossReyburn_FlamePillarSlotReset(OV_CPTR(OV_VPTR_AT(actor_bytes, 220)) + slot_idx * 28);
}
