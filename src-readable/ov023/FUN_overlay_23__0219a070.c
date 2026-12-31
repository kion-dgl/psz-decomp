// FUN_overlay_23__0219a070 - readable. matched: src/ov023/FUN_overlay_23__0219a070.c
/* Construct the Mother dash-lunge AI state object. */
#define OV_SELF_0219A070
#include "psz_ov023.h"

void *EnemyTower_MotherLungeStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherLungeVtable);
    return state_obj;
}
