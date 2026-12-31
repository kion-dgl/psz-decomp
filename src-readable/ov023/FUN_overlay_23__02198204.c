// FUN_overlay_23__02198204 - readable. matched: src/ov023/FUN_overlay_23__02198204.c
/* Construct the Rappy ambush/spawn AI state object. */
#define OV_SELF_02198204
#include "psz_ov023.h"

void *EnemyTower_RappyAmbushStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_RappyAmbushVtable);
    return state_obj;
}
