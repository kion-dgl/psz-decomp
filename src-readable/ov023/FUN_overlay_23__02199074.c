// FUN_overlay_23__02199074 - readable. matched: src/ov023/FUN_overlay_23__02199074.c
/* Construct the Booma wander/strafe AI state object. */
#define OV_SELF_02199074
#include "psz_ov023.h"

void *EnemyTower_BoomaWanderStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_BoomaWanderVtable);
    return state_obj;
}
