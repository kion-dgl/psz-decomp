// FUN_overlay_23__02199060 - readable. matched: src/ov023/FUN_overlay_23__02199060.c
/* Construct the Booma idle AI state object. */
#define OV_SELF_02199060
#include "psz_ov023.h"

void *EnemyTower_BoomaIdleStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_BoomaIdleVtable);
    return state_obj;
}
