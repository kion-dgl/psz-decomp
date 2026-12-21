// FUN_overlay_20__0219bc40 - readable. matched: src/ov020/FUN_overlay_20__0219bc40.c
/* Allocate the 6-slot fireball projectile pool and reset every slot. */
#define OV_SELF_0219BC40
#include "psz_ov020.h"

void BossReyburn_FireballPoolAlloc(unsigned char *actor_bytes)
{
    int slot_idx;
    OV_VPTR_AT(actor_bytes, 216) = G10_HeapAllocArray(
        6, 72, 0, OV020_INIT_CB(g_BossReyburn_FireballCtorThunk), 0);
    for (slot_idx = 0; slot_idx < 6; slot_idx++)
        BossReyburn_FireballSlotReset(OV_CPTR(OV_VPTR_AT(actor_bytes, 216)) + slot_idx * 72);
}
