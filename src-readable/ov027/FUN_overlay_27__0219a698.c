// FUN_overlay_27__0219a698 - readable. matched: src/ov027/FUN_overlay_27__0219a698.c
/* Deleting destructor for the Mole claw-slash AI state. */
#define OV_SELF_0219A698
#include "psz_ov027.h"

char *EnemyMakara_MoleClawDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
