// FUN_overlay_28__0219b07c - readable. matched: src/ov028/FUN_overlay_28__0219b07c.c
/* Release Izmaela's active blast effect handle if valid. */
#define OV_SELF_0219B07C
#include "psz_ov028.h"

void EnemyParu_IzmaelaReleaseBlastFx(EnemyParuIzmaelaActor *actor)
{
    if (actor->blast_fx_handle != ENEMY_PARU_HANDLE_NONE) {
        FieldHandleTable_ReleaseEntry(actor, actor->blast_fx_handle);
        actor->blast_fx_handle = ENEMY_PARU_HANDLE_NONE;
    }
}
