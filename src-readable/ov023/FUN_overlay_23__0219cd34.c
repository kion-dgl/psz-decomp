// FUN_overlay_23__0219cd34 - readable. matched: src/ov023/FUN_overlay_23__0219cd34.c
/* Delete the Mother idle AI state object. */
#define OV_SELF_0219CD34
#include "psz_ov023.h"

char *EnemyTower_MotherIdleDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
