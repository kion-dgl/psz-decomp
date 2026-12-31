// FUN_overlay_23__0219a0d4 - readable. matched: src/ov023/FUN_overlay_23__0219a0d4.c
/* Construct the Mother spiral-spin AI state object. */
#define OV_SELF_0219A0D4
#include "psz_ov023.h"

void *EnemyTower_MotherSpinStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherSpinVtable);
    return state_obj;
}
