// FUN_overlay_23__0219cc40 - readable. matched: src/ov023/FUN_overlay_23__0219cc40.c
/* Delete the Mother glide-combo AI state object. */
#define OV_SELF_0219CC40
#include "psz_ov023.h"

char *EnemyTower_MotherGlideDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
