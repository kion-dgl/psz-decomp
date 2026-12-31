// FUN_overlay_23__02198748 - readable. matched: src/ov023/FUN_overlay_23__02198748.c
/* Delete the Rappy ambush AI state object. */
#define OV_SELF_02198748
#include "psz_ov023.h"

char *EnemyTower_RappyAmbushDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
