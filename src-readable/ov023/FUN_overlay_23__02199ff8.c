// FUN_overlay_23__02199ff8 - readable. matched: src/ov023/FUN_overlay_23__02199ff8.c
/* Construct the Mother spawn AI state object. */
#define OV_SELF_02199FF8
#include "psz_ov023.h"

void *EnemyTower_MotherSpawnStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherSpawnVtable);
    return state_obj;
}
