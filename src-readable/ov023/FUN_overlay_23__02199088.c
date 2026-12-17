// FUN_overlay_23__02199088 - readable. matched: src/ov023/FUN_overlay_23__02199088.c
/* Construct the Booma chase/approach AI state object. */
#define OV_SELF_02199088
#include "psz_ov023.h"

void *EnemyTower_BoomaChaseStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_BoomaChaseVtable);
    return state_obj;
}
