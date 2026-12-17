// FUN_overlay_23__02198a0c - readable. matched: src/ov023/FUN_overlay_23__02198a0c.c
/* Delete the Rappy flinch AI state object. */
#define OV_SELF_02198A0C
#include "psz_ov023.h"

char *EnemyTower_RappyFlinchDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
