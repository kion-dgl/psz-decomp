// FUN_overlay_23__0219ce6c - readable. matched: src/ov023/FUN_overlay_23__0219ce6c.c
/* Delete the Mother flinch AI state object. */
#define OV_SELF_0219CE6C
#include "psz_ov023.h"

char *EnemyTower_MotherFlinchDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
