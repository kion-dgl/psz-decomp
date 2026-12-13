// FUN_overlay_27__0219a4e0 - readable. matched: src/ov027/FUN_overlay_27__0219a4e0.c
/* Deleting destructor for the Mole chase AI state. */
#define OV_SELF_0219A4E0
#include "psz_ov027.h"

char *EnemyMakara_MoleChaseDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
