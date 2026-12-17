// FUN_overlay_31__0219a0ac - readable. matched: src/ov031/FUN_overlay_31__0219a0ac.c
/* Allocate and attach a floor pillar hazard effect to the Blade's handle table. */
#define OV_SELF_0219A0AC
#include "psz_ov031.h"

void BossMother_BladeSpawnPillarFx(BossMotherBladeActor *blade, void *position, int hit_param)
{
    int slot = HandleTable_FindFreeSlot(blade);
    int owner_id;
    void *fx_obj;

    if (slot != BOSS_MOTHER_HANDLE_NONE) {
        fx_obj = psz_new(356);
        if (fx_obj) {
            owner_id = blade->actor_id;
            fx_obj = BossMother_PillarFxCtor(fx_obj, position, &owner_id, hit_param);
        }
        HandleTable_BindSlot(blade, fx_obj, slot, 0);
    }
}
