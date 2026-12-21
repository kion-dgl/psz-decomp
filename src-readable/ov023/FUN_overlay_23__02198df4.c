// FUN_overlay_23__02198df4 - readable. matched: src/ov023/FUN_overlay_23__02198df4.c
/* Delete the Rappy roam AI state object. */
#define OV_SELF_02198DF4
#include "psz_ov023.h"

char *EnemyTower_RappyRoamDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
