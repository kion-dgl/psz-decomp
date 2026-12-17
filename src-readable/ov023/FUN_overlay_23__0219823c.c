// FUN_overlay_23__0219823c - readable. matched: src/ov023/FUN_overlay_23__0219823c.c
/* Construct the Rappy flinch AI state object. */
#define OV_SELF_0219823C
#include "psz_ov023.h"

void *EnemyTower_RappyFlinchStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_RappyFlinchVtable);
    return state_obj;
}
