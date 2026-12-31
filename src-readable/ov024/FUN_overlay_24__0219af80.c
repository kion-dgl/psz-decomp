// FUN_overlay_24__0219af80 - readable. matched: src/ov024/FUN_overlay_24__0219af80.c
/* Delete the Vulture idle AI state object. */
#define OV_SELF_0219AF80
#include "psz_ov024.h"

void *EnemyGurhacia_VultureIdleState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
