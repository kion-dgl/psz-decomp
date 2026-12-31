// FUN_overlay_27__0219aa74 - readable. matched: src/ov027/FUN_overlay_27__0219aa74.c
/* Deleting destructor for the Mole burrow-spawn AI state. */
#define OV_SELF_0219AA74
#include "psz_ov027.h"

char *EnemyMakara_MoleBurrowDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
