// FUN_overlay_23__02198218 - readable. matched: src/ov023/FUN_overlay_23__02198218.c
/* Initialize an EnemyTower AI state base object with default vtable. */
#define OV_SELF_02198218
#include "psz_ov023.h"

void *EnemyTower_StateBaseCtor(unsigned int *state_obj)
{
    state_obj[0] = OV_U32(g_EnemyTower_StateBaseVtable);
    state_obj[1] = 0;
    state_obj[2] = 0;
    return state_obj;
}
