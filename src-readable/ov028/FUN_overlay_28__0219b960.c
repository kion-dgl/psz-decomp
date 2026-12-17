// FUN_overlay_28__0219b960 - readable. matched: src/ov028/FUN_overlay_28__0219b960.c
/* Delete the Izmaela backstep-orb AI state. */
#define OV_SELF_0219B960
#include "psz_ov028.h"

void *EnemyParu_IzmaelaBackstepDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
