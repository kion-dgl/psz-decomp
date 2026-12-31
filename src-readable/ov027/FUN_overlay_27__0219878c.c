// FUN_overlay_27__0219878c - readable. matched: src/ov027/FUN_overlay_27__0219878c.c
/* Deleting destructor for the Armadillo death AI state. */
#define OV_SELF_0219878C
#include "psz_ov027.h"

char *EnemyMakara_ArmadilloDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
