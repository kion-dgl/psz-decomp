// FUN_overlay_27__0219a798 - readable. matched: src/ov027/FUN_overlay_27__0219a798.c
/* Deleting destructor for the Mole death AI state. */
#define OV_SELF_0219A798
#include "psz_ov027.h"

char *EnemyMakara_MoleDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
