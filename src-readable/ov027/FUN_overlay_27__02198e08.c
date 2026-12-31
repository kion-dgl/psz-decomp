// FUN_overlay_27__02198e08 - readable. matched: src/ov027/FUN_overlay_27__02198e08.c
/* Deleting destructor for the Armadillo bounce-roll AI state. */
#define OV_SELF_02198E08
#include "psz_ov027.h"

char *EnemyMakara_ArmadilloBounceRollDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
