// FUN_overlay_24__0219bd3c - readable. matched: src/ov024/FUN_overlay_24__0219bd3c.c
/* Delete the Hyena approach AI state object. */
#define OV_SELF_0219BD3C
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaApproachState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
