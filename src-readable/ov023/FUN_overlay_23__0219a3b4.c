// FUN_overlay_23__0219a3b4 - readable. matched: src/ov023/FUN_overlay_23__0219a3b4.c
/* Delete the Mother spawn AI state object. */
#define OV_SELF_0219A3B4
#include "psz_ov023.h"

char *EnemyTower_MotherSpawnDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
