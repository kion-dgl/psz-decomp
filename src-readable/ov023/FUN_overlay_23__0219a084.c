// FUN_overlay_23__0219a084 - readable. matched: src/ov023/FUN_overlay_23__0219a084.c
/* Construct the Mother ranged-shot AI state object. */
#define OV_SELF_0219A084
#include "psz_ov023.h"

void *EnemyTower_MotherShotStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherShotVtable);
    return state_obj;
}
