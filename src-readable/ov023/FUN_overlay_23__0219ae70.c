// FUN_overlay_23__0219ae70 - readable. matched: src/ov023/FUN_overlay_23__0219ae70.c
/* Delete the Mother warp-blink AI state object. */
#define OV_SELF_0219AE70
#include "psz_ov023.h"

char *EnemyTower_MotherWarpDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
