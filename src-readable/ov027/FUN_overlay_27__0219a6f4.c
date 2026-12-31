// FUN_overlay_27__0219a6f4 - readable. matched: src/ov027/FUN_overlay_27__0219a6f4.c
/* Deleting destructor for the Mole flinch AI state. */
#define OV_SELF_0219A6F4
#include "psz_ov027.h"

char *EnemyMakara_MoleFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
