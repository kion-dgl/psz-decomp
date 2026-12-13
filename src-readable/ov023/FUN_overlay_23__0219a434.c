// FUN_overlay_23__0219a434 - readable. matched: src/ov023/FUN_overlay_23__0219a434.c
/* Delete the Mother death AI state object. */
#define OV_SELF_0219A434
#include "psz_ov023.h"

char *EnemyTower_MotherDeathDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
