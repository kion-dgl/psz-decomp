// FUN_overlay_25__02198e7c - readable. matched: src/ov025/FUN_overlay_25__02198e7c.c
/* Release the Seal actor's active breath attack effect handle if one is allocated. */
#define OV_SELF_02198E7C
#include "psz_ov025.h"

void EnemyOzette_SealReleaseAttackFx(EnemyOzetteSealActor *actor)
{
    if (OV_U32(actor->breath_fx_handle) != ENEMY_OZETTE_HANDLE_NONE_U) {
        FieldHandleTable_ReleaseEntry(actor, actor->breath_fx_handle);
        actor->breath_fx_handle = ENEMY_OZETTE_HANDLE_NONE;
    }
}
