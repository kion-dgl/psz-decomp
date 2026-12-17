// FUN_overlay_23__0219a034 - readable. matched: src/ov023/FUN_overlay_23__0219a034.c
/* Construct the Mother idle AI state object. */
#define OV_SELF_0219A034
#include "psz_ov023.h"

void *EnemyTower_MotherIdleStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherIdleVtable);
    return state_obj;
}
