// FUN_overlay_23__0219a0e8 - readable. matched: src/ov023/FUN_overlay_23__0219a0e8.c
/* Construct the Mother aura-burst AI state object. */
#define OV_SELF_0219A0E8
#include "psz_ov023.h"

void *EnemyTower_MotherBurstStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherBurstVtable);
    return state_obj;
}
