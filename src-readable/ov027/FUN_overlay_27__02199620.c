// FUN_overlay_27__02199620 - readable. matched: src/ov027/FUN_overlay_27__02199620.c
/* Deleting destructor for the Armadillo flinch AI state. */
#define OV_SELF_02199620
#include "psz_ov027.h"

char *EnemyMakara_ArmadilloFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
