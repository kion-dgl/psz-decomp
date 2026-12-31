// FUN_overlay_31__0219b9b0 - readable. matched: src/ov031/FUN_overlay_31__0219b9b0.c
/* Allocate and attach a falling meteor projectile effect to Mother Core's handle table. */
#define OV_SELF_0219B9B0
#include "psz_ov031.h"

void BossMother_CoreSpawnMeteorFx(BossMotherCoreActor *core, void *position, void *velocity, int life)
{
    int slot = HandleTable_FindFreeSlot(core);

    if (slot != BOSS_MOTHER_HANDLE_NONE) {
        void *fx_obj = psz_new(272);
        if (fx_obj) {
            int owner_id = core->actor_id;
            fx_obj = BossMother_MeteorFxCtor(fx_obj, position, velocity, life, &owner_id);
        }
        HandleTable_BindSlot(core, fx_obj, slot, 0);
    }
}
