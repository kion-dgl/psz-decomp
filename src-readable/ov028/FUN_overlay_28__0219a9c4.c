// FUN_overlay_28__0219a9c4 - readable. matched: src/ov028/FUN_overlay_28__0219a9c4.c
/* Delete the Bolix idle AI state. */
#define OV_SELF_0219A9C4
#include "psz_ov028.h"

void *EnemyParu_BolixIdleDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
