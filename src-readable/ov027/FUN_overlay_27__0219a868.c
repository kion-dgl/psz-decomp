// FUN_overlay_27__0219a868 - readable. matched: src/ov027/FUN_overlay_27__0219a868.c
/* Deleting destructor for the Mole rock-throw AI state. */
#define OV_SELF_0219A868
#include "psz_ov027.h"

char *EnemyMakara_MoleRockDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
