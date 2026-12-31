// FUN_overlay_28__0219b600 - readable. matched: src/ov028/FUN_overlay_28__0219b600.c
/* Delete the Izmaela spawn AI state. */
#define OV_SELF_0219B600
#include "psz_ov028.h"

void *EnemyParu_IzmaelaSpawnDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
