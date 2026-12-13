// FUN_overlay_31__0219a0ec - readable. matched: src/ov031/FUN_overlay_31__0219a0ec.c
/* Allocate and attach a landing/stagger ring effect to the Blade's handle table. */
#define OV_SELF_0219A0EC
#include "psz_ov031.h"

void BossMother_BladeSpawnRingFx(BossMotherBladeActor *blade)
{
    int slot = HandleTable_FindFreeSlot(blade);
    void *fx_obj;
    unsigned int owner_id;

    if (slot != BOSS_MOTHER_HANDLE_NONE) {
        fx_obj = psz_new(260);
        if (fx_obj) {
            owner_id = OV_U32(blade->actor_id);
            fx_obj = BossMother_RingFxCtor(fx_obj, &blade->pos, &owner_id);
        }
        HandleTable_BindSlot(blade, fx_obj, slot, 0);
    }
}
