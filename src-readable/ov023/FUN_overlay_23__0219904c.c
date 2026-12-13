// FUN_overlay_23__0219904c - readable. matched: src/ov023/FUN_overlay_23__0219904c.c
/* Construct the Booma spawn AI state object. */
#define OV_SELF_0219904C
#include "psz_ov023.h"

void *EnemyTower_BoomaSpawnStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_BoomaSpawnVtable);
    return state_obj;
}
