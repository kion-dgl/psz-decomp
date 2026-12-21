// FUN_overlay_23__02198228 - readable. matched: src/ov023/FUN_overlay_23__02198228.c
/* Construct the Rappy flee/escape AI state object. */
#define OV_SELF_02198228
#include "psz_ov023.h"

void *EnemyTower_RappyFleeStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_RappyFleeVtable);
    return state_obj;
}
