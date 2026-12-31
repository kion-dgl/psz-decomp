// FUN_overlay_23__0219b758 - readable. matched: src/ov023/FUN_overlay_23__0219b758.c
/* Delete the Mother ranged-shot AI state object. */
#define OV_SELF_0219B758
#include "psz_ov023.h"

char *EnemyTower_MotherShotDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
