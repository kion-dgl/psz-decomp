// FUN_overlay_31__0219b9f8 - readable. matched: src/ov031/FUN_overlay_31__0219b9f8.c
/* Allocate and attach a ground impact blast effect to Mother Core's handle table. */
#define OV_SELF_0219B9F8
#include "psz_ov031.h"

void BossMother_CoreSpawnBlastFx(BossMotherCoreActor *core, void *position)
{
    int slot = HandleTable_FindFreeSlot(core);
    int owner_id;
    void *fx_obj;

    if (slot != BOSS_MOTHER_HANDLE_NONE) {
        fx_obj = psz_new(352);
        if (fx_obj) {
            owner_id = core->actor_id;
            fx_obj = BossMother_BlastFxCtor(fx_obj, position, &owner_id);
        }
        HandleTable_BindSlot(core, fx_obj, slot, 0);
    }
}
