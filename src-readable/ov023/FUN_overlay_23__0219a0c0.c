// FUN_overlay_23__0219a0c0 - readable. matched: src/ov023/FUN_overlay_23__0219a0c0.c
/* Construct the Mother warp-blink AI state object. */
#define OV_SELF_0219A0C0
#include "psz_ov023.h"

void *EnemyTower_MotherWarpStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherWarpVtable);
    return state_obj;
}
