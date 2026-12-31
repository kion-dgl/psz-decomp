// FUN_overlay_23__0219909c - readable. matched: src/ov023/FUN_overlay_23__0219909c.c
/* Construct the Booma claw-swipe attack AI state object. */
#define OV_SELF_0219909C
#include "psz_ov023.h"

void *EnemyTower_BoomaSwipeStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_BoomaSwipeVtable);
    return state_obj;
}
