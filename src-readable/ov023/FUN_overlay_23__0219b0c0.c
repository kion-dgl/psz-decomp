// FUN_overlay_23__0219b0c0 - readable. matched: src/ov023/FUN_overlay_23__0219b0c0.c
/* Delete the Mother spiral-spin AI state object. */
#define OV_SELF_0219B0C0
#include "psz_ov023.h"

char *EnemyTower_MotherSpinDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
