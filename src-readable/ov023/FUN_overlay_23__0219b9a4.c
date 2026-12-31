// FUN_overlay_23__0219b9a4 - readable. matched: src/ov023/FUN_overlay_23__0219b9a4.c
/* Delete the Mother hover-chase AI state object. */
#define OV_SELF_0219B9A4
#include "psz_ov023.h"

char *EnemyTower_MotherHoverDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
