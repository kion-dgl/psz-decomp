// FUN_overlay_28__0219b0f0 - readable. matched: src/ov028/FUN_overlay_28__0219b0f0.c
/* Release Izmaela's active blast collider handle if valid. */
#define OV_SELF_0219B0F0
#include "psz_ov028.h"

void EnemyParu_IzmaelaReleaseBlastCol(EnemyParuIzmaelaActor *actor)
{
    if (actor->blast_col_handle != ENEMY_PARU_HANDLE_NONE) {
        ColliderPool_ReleaseSlot(actor, actor->blast_col_handle);
        actor->blast_col_handle = ENEMY_PARU_HANDLE_NONE;
    }
}
