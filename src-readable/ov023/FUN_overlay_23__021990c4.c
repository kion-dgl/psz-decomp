// FUN_overlay_23__021990c4 - readable. matched: src/ov023/FUN_overlay_23__021990c4.c
/* Construct the Booma death AI state object. */
#define OV_SELF_021990C4
#include "psz_ov023.h"

void *EnemyTower_BoomaDeathStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_BoomaDeathVtable);
    return state_obj;
}
