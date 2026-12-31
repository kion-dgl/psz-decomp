// FUN_overlay_23__0219acbc - readable. matched: src/ov023/FUN_overlay_23__0219acbc.c
/* Delete the Mother turn-sweep AI state object. */
#define OV_SELF_0219ACBC
#include "psz_ov023.h"

char *EnemyTower_MotherSweepDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
