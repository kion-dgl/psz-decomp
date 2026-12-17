// FUN_overlay_23__0219a098 - readable. matched: src/ov023/FUN_overlay_23__0219a098.c
/* Construct the Mother glide-combo AI state object. */
#define OV_SELF_0219A098
#include "psz_ov023.h"

void *EnemyTower_MotherGlideStateCtor(unsigned int *state_obj)
{
    EnemyTower_StateBaseCtor(state_obj);
    state_obj[0] = OV_U32(g_EnemyTower_MotherGlideVtable);
    return state_obj;
}
