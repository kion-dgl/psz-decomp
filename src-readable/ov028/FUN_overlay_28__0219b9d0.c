// FUN_overlay_28__0219b9d0 - readable. matched: src/ov028/FUN_overlay_28__0219b9d0.c
/* Delete the Izmaela ranged-shot AI state. */
#define OV_SELF_0219B9D0
#include "psz_ov028.h"

void *EnemyParu_IzmaelaShotDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
