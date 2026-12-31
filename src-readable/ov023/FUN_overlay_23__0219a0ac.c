// FUN_overlay_23__0219a0ac - readable. matched: src/ov023/FUN_overlay_23__0219a0ac.c
/* Construct the Mother triple-slash AI state object. */
#define OV_SELF_0219A0AC
#include "psz_ov023.h"

void *EnemyTower_MotherSlashStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherSlashVtable);
    return state_obj;
}
