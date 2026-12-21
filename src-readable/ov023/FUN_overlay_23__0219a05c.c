// FUN_overlay_23__0219a05c - readable. matched: src/ov023/FUN_overlay_23__0219a05c.c
/* Construct the Mother hover-chase AI state object. */
#define OV_SELF_0219A05C
#include "psz_ov023.h"

void *EnemyTower_MotherHoverStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherHoverVtable);
    return state_obj;
}
