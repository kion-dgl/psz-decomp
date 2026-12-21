// FUN_overlay_28__02199e40 - readable. matched: src/ov028/FUN_overlay_28__02199e40.c
/* Delete the Frunaked charge-attack AI state. */
#define OV_SELF_02199E40
#include "psz_ov028.h"

void *EnemyParu_FrunakedChargeDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
