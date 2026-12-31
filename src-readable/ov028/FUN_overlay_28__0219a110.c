// FUN_overlay_28__0219a110 - readable. matched: src/ov028/FUN_overlay_28__0219a110.c
/* Delete the Bolix charge AI state. */
#define OV_SELF_0219A110
#include "psz_ov028.h"

void *EnemyParu_BolixChargeDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
