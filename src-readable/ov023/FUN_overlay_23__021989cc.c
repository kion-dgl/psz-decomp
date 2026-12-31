// FUN_overlay_23__021989cc - readable. matched: src/ov023/FUN_overlay_23__021989cc.c
/* Delete the Rappy flee AI state object. */
#define OV_SELF_021989CC
#include "psz_ov023.h"

char *EnemyTower_RappyFleeDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
