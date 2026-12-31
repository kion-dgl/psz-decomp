// FUN_overlay_28__02199400 - readable. matched: src/ov028/FUN_overlay_28__02199400.c
/* Release Frunaked's active breath effect handle if valid. */
#define OV_SELF_02199400
#include "psz_ov028.h"

void EnemyParu_FrunakedReleaseBreathFx(EnemyParuFrunakedActor *actor)
{
    if (actor->breath_fx_handle != ENEMY_PARU_HANDLE_NONE) {
        FieldHandleTable_ReleaseEntry(actor, actor->breath_fx_handle);
        actor->breath_fx_handle = ENEMY_PARU_HANDLE_NONE;
    }
}
