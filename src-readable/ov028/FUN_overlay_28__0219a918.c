// FUN_overlay_28__0219a918 - readable. matched: src/ov028/FUN_overlay_28__0219a918.c
/* Delete the Bolix death AI state. */
#define OV_SELF_0219A918
#include "psz_ov028.h"

void *EnemyParu_BolixDeathDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
