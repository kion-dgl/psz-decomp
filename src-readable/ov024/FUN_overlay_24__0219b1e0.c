// FUN_overlay_24__0219b1e0 - readable. matched: src/ov024/FUN_overlay_24__0219b1e0.c
/* Delete the Vulture death-retreat AI state object. */
#define OV_SELF_0219B1E0
#include "psz_ov024.h"

void *EnemyGurhacia_VultureRetreatState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
