// FUN_overlay_23__02198250 - readable. matched: src/ov023/FUN_overlay_23__02198250.c
/* Construct the Rappy roam/peck AI state object. */
#define OV_SELF_02198250
#include "psz_ov023.h"

void *EnemyTower_RappyRoamStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_RappyRoamVtable);
    return state_obj;
}
