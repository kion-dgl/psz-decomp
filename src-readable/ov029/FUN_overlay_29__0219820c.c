// FUN_overlay_29__0219820c - readable. matched: src/ov029/FUN_overlay_29__0219820c.c
/* Deleting destructor for the Finjer flinch AI state. */
#define OV_SELF_0219820C
#include "psz_ov029.h"

char *EnemyArca_FinjerFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
