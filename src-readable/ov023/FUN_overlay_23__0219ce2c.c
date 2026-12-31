// FUN_overlay_23__0219ce2c - readable. matched: src/ov023/FUN_overlay_23__0219ce2c.c
/* Delete the Mother aura-burst AI state object. */
#define OV_SELF_0219CE2C
#include "psz_ov023.h"

char *EnemyTower_MotherBurstDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
