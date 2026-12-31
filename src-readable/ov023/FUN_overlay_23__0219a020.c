// FUN_overlay_23__0219a020 - readable. matched: src/ov023/FUN_overlay_23__0219a020.c
/* Construct the Mother death AI state object. */
#define OV_SELF_0219A020
#include "psz_ov023.h"

void *EnemyTower_MotherDeathStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherDeathVtable);
    return state_obj;
}
