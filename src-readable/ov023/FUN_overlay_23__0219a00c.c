// FUN_overlay_23__0219a00c - readable. matched: src/ov023/FUN_overlay_23__0219a00c.c
/* Construct the Mother flinch AI state object. */
#define OV_SELF_0219A00C
#include "psz_ov023.h"

void *EnemyTower_MotherFlinchStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherFlinchVtable);
    return state_obj;
}
