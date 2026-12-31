// FUN_overlay_24__0219b098 - readable. matched: src/ov024/FUN_overlay_24__0219b098.c
/* Delete the Vulture flinch AI state object. */
#define OV_SELF_0219B098
#include "psz_ov024.h"

void *EnemyGurhacia_VultureFlinchState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
