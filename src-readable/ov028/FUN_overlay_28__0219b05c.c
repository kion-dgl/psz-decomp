// FUN_overlay_28__0219b05c - readable. matched: src/ov028/FUN_overlay_28__0219b05c.c
/* Release Izmaela's active orb effect handle if valid. */
#define OV_SELF_0219B05C
#include "psz_ov028.h"

void EnemyParu_IzmaelaReleaseOrbFx(EnemyParuIzmaelaActor *actor)
{
    if (actor->orb_fx_handle != ENEMY_PARU_HANDLE_NONE) {
        FieldHandleTable_ReleaseEntry(actor, actor->orb_fx_handle);
        actor->orb_fx_handle = ENEMY_PARU_HANDLE_NONE;
    }
}
