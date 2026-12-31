// FUN_overlay_27__02199a48 - readable. matched: src/ov027/FUN_overlay_27__02199a48.c
/* Release the Mole rock-attack collider and effect once its handle table drains. */
#define OV_SELF_02199A48
#include "psz_ov027.h"

void EnemyMakara_MoleCleanupRockAttack(EnemyMakaraMoleActor *actor)
{
    if (actor->proj_active && HandleTable_IsEmpty(actor)) {
        FieldHandleTable_ReleaseEntry(actor, actor->proj_fx_handle);
        actor->proj_fx_handle = ENEMY_MAKARA_HANDLE_NONE;
        ColliderPool_ReleaseSlot(actor, actor->proj_collider);
        actor->proj_collider = ENEMY_MAKARA_HANDLE_NONE;
        actor->proj_active = 0;
    }
}
