// FUN_overlay_23__021990b0 - readable. matched: src/ov023/FUN_overlay_23__021990b0.c
/* Construct the Booma flinch AI state object. */
#define OV_SELF_021990B0
#include "psz_ov023.h"

void *EnemyTower_BoomaFlinchStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_BoomaFlinchVtable);
    return state_obj;
}
