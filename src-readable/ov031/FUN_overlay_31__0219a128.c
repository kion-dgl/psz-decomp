// FUN_overlay_31__0219a128 - readable. matched: src/ov031/FUN_overlay_31__0219a128.c
/* Allocate and attach a combo shockwave hazard effect to the Blade's handle table. */
#define OV_SELF_0219A128
#include "psz_ov031.h"

void BossMother_BladeSpawnShockwaveFx(BossMotherBladeActor *blade, int hit_param)
{
    int slot = HandleTable_FindFreeSlot(blade);

    if (slot != BOSS_MOTHER_HANDLE_NONE) {
        void *fx_obj = psz_new(360);
        if (fx_obj) {
            int blade_slot = blade->blade_slot;
            int owner_id = blade->actor_id;
            fx_obj = BossMother_ShockwaveFxCtor(fx_obj, &blade->pos, &owner_id, hit_param, g_BossMother_BladeModeSfx[blade_slot]);
        }
        HandleTable_BindSlot(blade, fx_obj, slot, 0);
    }
}
