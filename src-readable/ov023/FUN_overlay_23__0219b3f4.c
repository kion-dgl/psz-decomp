// FUN_overlay_23__0219b3f4 - readable. matched: src/ov023/FUN_overlay_23__0219b3f4.c
/* Delete the Mother dash-lunge AI state object. */
#define OV_SELF_0219B3F4
#include "psz_ov023.h"

char *EnemyTower_MotherLungeDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
