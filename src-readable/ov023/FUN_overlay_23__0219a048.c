// FUN_overlay_23__0219a048 - readable. matched: src/ov023/FUN_overlay_23__0219a048.c
/* Construct the Mother turn-sweep AI state object. */
#define OV_SELF_0219A048
#include "psz_ov023.h"

void *EnemyTower_MotherSweepStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherSweepVtable);
    return state_obj;
}
