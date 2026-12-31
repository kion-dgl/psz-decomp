// FUN_overlay_28__0219a880 - readable. matched: src/ov028/FUN_overlay_28__0219a880.c
/* Delete the Bolix flinch AI state. */
#define OV_SELF_0219A880
#include "psz_ov028.h"

void *EnemyParu_BolixFlinchDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
