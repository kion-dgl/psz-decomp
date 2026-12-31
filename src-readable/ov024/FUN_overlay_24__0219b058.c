// FUN_overlay_24__0219b058 - readable. matched: src/ov024/FUN_overlay_24__0219b058.c
/* Delete the Vulture swoop-attack AI state object. */
#define OV_SELF_0219B058
#include "psz_ov024.h"

void *EnemyGurhacia_VultureAttackState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
