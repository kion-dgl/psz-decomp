// FUN_overlay_28__0219a840 - readable. matched: src/ov028/FUN_overlay_28__0219a840.c
/* Delete the Bolix melee AI state. */
#define OV_SELF_0219A840
#include "psz_ov028.h"

void *EnemyParu_BolixMeleeDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
