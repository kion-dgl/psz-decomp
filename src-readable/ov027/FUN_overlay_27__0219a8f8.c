// FUN_overlay_27__0219a8f8 - readable. matched: src/ov027/FUN_overlay_27__0219a8f8.c
/* Deleting destructor for the Mole idle AI state. */
#define OV_SELF_0219A8F8
#include "psz_ov027.h"

char *EnemyMakara_MoleIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
